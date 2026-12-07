/* ===========================================================================
 * analyze.c - analisador semantico do compilador C-
 *
 * Mesma estrutura do analyze.c do TINY (Louden): um percurso generico da
 * arvore (traverse) usado em duas passadas.
 *
 *  1. buildSymtab (pre-ordem): insere as declaracoes na tabela de simbolos,
 *     abrindo um escopo por funcao e por bloco aninhado, e liga cada uso de
 *     identificador (IdK, ArrIdK, CallK) a sua declaracao (campo 'decl').
 *     Assim, todo nome precisa ter sido declarado antes do uso.
 *
 *  2. typeCheck (pos-ordem): calcula o tipo de cada expressao a partir dos
 *     tipos das subexpressoes (sintese de tipos, livro do dragao 6.5.1) e
 *     confere atribuicoes, operacoes, chamadas, indices, condicoes e
 *     retornos.
 *
 * Os tipos de uma expressao sao Integer (valor int), IntArray (vetor sem
 * indice, so aceito como argumento de parametro vetor) e Void (chamada de
 * funcao void, que nao produz valor). Um nome que ja gerou erro recebe
 * ErrorType, aceito em qualquer contexto, para nao gerar erros em cascata.
 * ===========================================================================
 */
#include <stdarg.h>

#include "analyze.h"
#include "symtab.h"
#include "util.h"

/* ---------------------------------------------------------------------------
 * Erros semanticos: guardados durante as passadas e impressos em ordem de
 * linha por reportSemanticErrors.
 * ------------------------------------------------------------------------- */
typedef struct {
    int line;
    int seq;      /* ordem em que o erro foi encontrado (desempate) */
    char *text;
} SemanticError;

static SemanticError *errors;
static int errorCount;
static int errorCapacity;

static void semanticError(const char *name, int line, const char *format, ...)
{
    char reason[256];
    char text[512];
    va_list args;

    va_start(args, format);
    vsnprintf(reason, sizeof(reason), format, args);
    va_end(args);
    snprintf(text, sizeof(text), "ERRO SEMÂNTICO: %s LINHA: %d (%s)",
             name, line, reason);

    if (errorCount == errorCapacity) {
        errorCapacity = errorCapacity == 0 ? 16 : errorCapacity * 2;
        errors = realloc(errors, errorCapacity * sizeof(*errors));
        if (errors == NULL) {
            perror("realloc");
            exit(EXIT_FAILURE);
        }
    }
    errors[errorCount].line = line;
    errors[errorCount].seq = errorCount;
    errors[errorCount].text = copyString(text);
    errorCount++;
}

static int compareErrors(const void *a, const void *b)
{
    const SemanticError *x = a;
    const SemanticError *y = b;

    if (x->line != y->line)
        return x->line - y->line;
    return x->seq - y->seq;
}

int reportSemanticErrors(FILE *listing)
{
    int i;

    if (errorCount > 1)
        qsort(errors, errorCount, sizeof(*errors), compareErrors);
    for (i = 0; i < errorCount; i++)
        fprintf(listing, "%s\n", errors[i].text);
    return errorCount;
}

/* ---------------------------------------------------------------------------
 * Percurso generico da arvore (igual ao do TINY)
 * ------------------------------------------------------------------------- */
static void traverse(TreeNode *t,
                     void (*preProc)(TreeNode *),
                     void (*postProc)(TreeNode *))
{
    while (t != NULL) {
        int i;

        preProc(t);
        for (i = 0; i < MAXCHILDREN; i++)
            traverse(t->child[i], preProc, postProc);
        postProc(t);
        t = t->sibling;
    }
}

static int isDecl(const TreeNode *t, DeclKind kind)
{
    return t != NULL && t->nodekind == DeclK && t->kind.decl == kind;
}

static int isArrayDecl(const TreeNode *decl)
{
    return isDecl(decl, ArrVarK) || isDecl(decl, ArrParamK);
}

/* nome usado na mensagem de erro de uma expressao: o primeiro identificador
 * que aparece nela                                                         */
static const char *exprName(const TreeNode *t)
{
    static char number[16];
    const char *name;

    if (t == NULL || t->nodekind != ExpK)
        return "?";
    switch (t->kind.exp) {
    case IdK:
    case ArrIdK:
    case CallK:
        return t->attr.name;
    case ConstK:
        snprintf(number, sizeof(number), "%d", t->attr.val);
        return number;
    case AssignK:
    case OpK:
        name = exprName(t->child[0]);
        return strcmp(name, "?") != 0 ? name : exprName(t->child[1]);
    }
    return "?";
}

/* ===========================================================================
 * Passada 1: construcao da tabela de simbolos
 * ===========================================================================
 */

/* declaracoes predefinidas: int input(void) e void output(int x) */
static TreeNode *builtins;

/* declaracao de main encontrada no nivel global (pode ser chamada antes de
 * ser declarada, como input e output)                                     */
static TreeNode *mainDecl;

/* 1 entre a declaracao de uma funcao e o bloco do seu corpo: os parametros
 * e as declaracoes locais do corpo ficam no mesmo escopo                  */
static int enteringFunction;

static TreeNode *newBuiltin(const char *name, ExpType type, TreeNode *params)
{
    TreeNode *fun = newDeclNode(FunK, type, 0);

    fun->attr.name = copyString(name);
    fun->child[0] = params;
    return fun;
}

static void declareBuiltins(void)
{
    TreeNode *input;
    TreeNode *output;
    TreeNode *param;

    param = newDeclNode(ParamK, Integer, 0);
    param->attr.name = copyString("x");

    input = newBuiltin("input", Integer, NULL);
    output = newBuiltin("output", Void, param);
    input->sibling = output;
    builtins = input;

    st_insert(input->attr.name, input, 0);
    st_insert(output->attr.name, output, 0);
}

static void declare(TreeNode *t)
{
    if (st_lookupCurrent(t->attr.name) != NULL) {
        semanticError(t->attr.name, t->lineno,
                      "'%s' ja foi declarado no escopo %s",
                      t->attr.name, st_scopeName());
        return;
    }
    st_insert(t->attr.name, t, t->lineno);
}

static void insertNode(TreeNode *t)
{
    BucketList entry;

    switch (t->nodekind) {
    case DeclK:
        if (t->kind.decl != FunK && t->type == Void)
            semanticError(t->attr.name, t->lineno,
                          "variavel '%s' declarada como void", t->attr.name);
        declare(t);
        if (t->kind.decl == FunK) {
            st_enterScope(t->attr.name);
            enteringFunction = 1;
        }
        break;

    case StmtK:
        if (t->kind.stmt == CompoundK) {
            if (enteringFunction)
                enteringFunction = 0;     /* corpo: escopo da funcao */
            else
                st_enterScope(st_scopeName());   /* bloco aninhado */
        }
        break;

    case ExpK:
        if (t->kind.exp != IdK && t->kind.exp != ArrIdK &&
            t->kind.exp != CallK)
            break;
        entry = st_lookup(t->attr.name);
        if (entry != NULL) {
            t->decl = entry->decl;
            st_addLine(entry, t->lineno);
        } else if (t->kind.exp == CallK && mainDecl != NULL &&
                   strcmp(t->attr.name, "main") == 0) {
            t->decl = mainDecl;           /* main dispensa declaracao previa */
        } else if (t->kind.exp == CallK) {
            semanticError(t->attr.name, t->lineno,
                          "funcao '%s' nao declarada", t->attr.name);
        } else {
            semanticError(t->attr.name, t->lineno,
                          "variavel '%s' nao declarada", t->attr.name);
        }
        break;
    }
}

static void leaveNode(TreeNode *t)
{
    /* escopo global = 1, funcao = 2, blocos aninhados = 3 ou mais */
    if (isDecl(t, FunK))
        st_exitScope();
    else if (t->nodekind == StmtK && t->kind.stmt == CompoundK &&
             st_depth() > 2)
        st_exitScope();
}

/* a ultima declaracao do programa deve ser void main(void) */
static void checkMain(TreeNode *syntaxTree)
{
    TreeNode *last = syntaxTree;

    while (last != NULL && last->sibling != NULL)
        last = last->sibling;

    if (mainDecl == NULL)
        semanticError("main", endLine, "funcao main nao declarada");
    else if (mainDecl != last)
        semanticError("main", mainDecl->lineno,
                      "main deve ser a ultima declaracao do programa");
    else if (mainDecl->type != Void || mainDecl->child[0] != NULL)
        semanticError("main", mainDecl->lineno,
                      "main deve ser declarada como void main(void)");
}

void buildSymtab(TreeNode *syntaxTree)
{
    TreeNode *t;

    /* com mais de uma main, guarda a ultima: e ela que deve fechar o
     * programa, e as anteriores sao acusadas como redeclaracao          */
    mainDecl = NULL;
    for (t = syntaxTree; t != NULL; t = t->sibling)
        if (isDecl(t, FunK) && strcmp(t->attr.name, "main") == 0)
            mainDecl = t;

    st_enterScope("global");
    declareBuiltins();
    enteringFunction = 0;
    traverse(syntaxTree, insertNode, leaveNode);
    checkMain(syntaxTree);
}

/* ===========================================================================
 * Passada 2: checagem de tipos
 * ===========================================================================
 */

/* funcao cujo corpo esta sendo checado (para os comandos return) */
static TreeNode *currentFunction;

/* 1 se o corpo da funcao atual tem algum comando return */
static int returnSeen;

static void enterFunction(TreeNode *t)
{
    if (isDecl(t, FunK)) {
        currentFunction = t;
        returnSeen = 0;
    }
}

/* exige que a expressao 'e' tenha valor int; 'context' diz onde ela esta.
 * ErrorType e aceito: o erro dessa expressao ja foi acusado              */
static void requireInt(const TreeNode *e, const char *context)
{
    if (e == NULL || e->type == Integer || e->type == ErrorType)
        return;
    if (e->type == IntArray)
        semanticError(exprName(e), e->lineno,
                      "vetor '%s' usado sem indice em %s",
                      exprName(e), context);
    else
        semanticError(exprName(e), e->lineno,
                      "funcao void '%s' nao retorna valor para %s",
                      exprName(e), context);
}

/* confere os argumentos de uma chamada contra os parametros da funcao */
static void checkArguments(TreeNode *call, TreeNode *fun)
{
    TreeNode *param = fun->child[0];
    TreeNode *arg = call->child[0];
    int position = 1;

    while (param != NULL && arg != NULL) {
        if (arg->type == ErrorType) {
            /* erro ja acusado (nome nao declarado, por exemplo): o tipo do
             * argumento e desconhecido, entao nao e comparado            */
        } else if (isDecl(param, ArrParamK)) {
            if (arg->type != IntArray)
                semanticError(call->attr.name, arg->lineno,
                              "argumento %d de '%s' deve ser um vetor",
                              position, call->attr.name);
        } else if (arg->type == IntArray) {
            semanticError(call->attr.name, arg->lineno,
                          "argumento %d de '%s' deve ser int, nao vetor",
                          position, call->attr.name);
        } else if (arg->type == Void) {
            semanticError(call->attr.name, arg->lineno,
                          "argumento %d de '%s' e uma funcao void",
                          position, call->attr.name);
        }
        param = param->sibling;
        arg = arg->sibling;
        position++;
    }

    if (param != NULL || arg != NULL) {
        int params = 0;
        int args = 0;

        for (param = fun->child[0]; param != NULL; param = param->sibling)
            params++;
        for (arg = call->child[0]; arg != NULL; arg = arg->sibling)
            args++;
        semanticError(call->attr.name, call->lineno,
                      "'%s' espera %d argumento(s), mas recebeu %d",
                      call->attr.name, params, args);
    }
}

static void checkExp(TreeNode *t)
{
    TreeNode *decl = t->decl;

    switch (t->kind.exp) {
    case ConstK:
        t->type = Integer;
        break;

    case IdK:
        t->type = Integer;
        if (decl == NULL) {
            t->type = ErrorType;          /* ja acusada como nao declarada */
        } else if (isDecl(decl, FunK)) {
            semanticError(t->attr.name, t->lineno,
                          "funcao '%s' usada como variavel", t->attr.name);
            t->type = ErrorType;
        } else if (isArrayDecl(decl)) {
            t->type = IntArray;
        }
        break;

    case ArrIdK:
        t->type = Integer;
        if (isDecl(decl, FunK))
            semanticError(t->attr.name, t->lineno,
                          "funcao '%s' usada como vetor", t->attr.name);
        else if (decl != NULL && !isArrayDecl(decl))
            semanticError(t->attr.name, t->lineno,
                          "'%s' nao e um vetor", t->attr.name);
        requireInt(t->child[0], "indice de vetor");
        break;

    case CallK:
        t->type = ErrorType;
        if (decl == NULL)
            break;                        /* ja acusada como nao declarada */
        if (!isDecl(decl, FunK)) {
            semanticError(t->attr.name, t->lineno,
                          "'%s' nao e uma funcao", t->attr.name);
            break;
        }
        checkArguments(t, decl);
        t->type = decl->type;
        break;

    case OpK:
        requireInt(t->child[0], "expressao");
        requireInt(t->child[1], "expressao");
        t->type = Integer;
        break;

    case AssignK:
        if (t->child[0]->type == IntArray)
            semanticError(exprName(t->child[0]), t->child[0]->lineno,
                          "atribuicao ao vetor '%s' sem indice",
                          exprName(t->child[0]));
        requireInt(t->child[1], "atribuicao");
        t->type = Integer;
        break;
    }
}

static void checkStmt(TreeNode *t)
{
    switch (t->kind.stmt) {
    case IfK:
        requireInt(t->child[0], "condicao do if");
        break;

    case WhileK:
        requireInt(t->child[0], "condicao do while");
        break;

    case ReturnK:
        if (currentFunction == NULL)
            break;
        returnSeen = 1;
        if (currentFunction->type == Void && t->child[0] != NULL)
            semanticError(currentFunction->attr.name, t->lineno,
                          "funcao void '%s' nao pode retornar valor",
                          currentFunction->attr.name);
        else if (currentFunction->type == Integer && t->child[0] == NULL)
            semanticError(currentFunction->attr.name, t->lineno,
                          "funcao int '%s' deve retornar um valor",
                          currentFunction->attr.name);
        else if (currentFunction->type == Integer)
            requireInt(t->child[0], "retorno");
        break;

    case CompoundK:
        break;
    }
}

static void checkNode(TreeNode *t)
{
    switch (t->nodekind) {
    case ExpK:
        checkExp(t);
        break;
    case StmtK:
        checkStmt(t);
        break;
    case DeclK:
        /* o tamanho de um vetor deve ser um NUM positivo (apendice A.2) */
        if (isDecl(t, ArrVarK) &&
            (t->child[0] == NULL || t->child[0]->nodekind != ExpK ||
             t->child[0]->kind.exp != ConstK || t->child[0]->attr.val <= 0))
            semanticError(t->attr.name, t->lineno,
                          "tamanho do vetor '%s' deve ser um numero positivo",
                          t->attr.name);
        /* funcao int deve retornar valor (apendice A.2): o corpo precisa
         * ter ao menos um return. Nao se verifica se todos os caminhos do
         * corpo chegam a um return, o que exigiria analise de fluxo.      */
        if (isDecl(t, FunK) && t->type == Integer && !returnSeen)
            semanticError(t->attr.name, t->lineno,
                          "funcao int '%s' nao tem comando return",
                          t->attr.name);
        break;
    }
}

void typeCheck(TreeNode *syntaxTree)
{
    currentFunction = NULL;
    traverse(syntaxTree, enterFunction, checkNode);
}

void freeAnalysis(void)
{
    int i;

    for (i = 0; i < errorCount; i++)
        free(errors[i].text);
    free(errors);
    errors = NULL;
    errorCount = errorCapacity = 0;

    st_free();
    freeTree(builtins);
    builtins = NULL;
}
