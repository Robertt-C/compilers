/* ===========================================================================
 * util.c - criacao e impressao da arvore sintatica do compilador C-
 *
 * Baseado em util.c do compilador TINY (Louden), estendido com os nos de
 * declaracao, chamada de funcao e vetores do C-.
 * ===========================================================================
 */
#include "util.h"
#include "parser.h"   /* valores dos tokens dos operadores */

static TreeNode *newNode(NodeKind nodekind, int line)
{
    TreeNode *t = malloc(sizeof(TreeNode));
    int i;

    if (t == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < MAXCHILDREN; i++)
        t->child[i] = NULL;
    t->sibling = NULL;
    t->lineno = line;
    t->nodekind = nodekind;
    t->attr.name = NULL;
    t->type = Void;
    t->decl = NULL;
    return t;
}

char *copyString(const char *s)
{
    size_t length;
    char *copy;

    if (s == NULL)
        return NULL;
    length = strlen(s) + 1;
    copy = malloc(length);
    if (copy == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    memcpy(copy, s, length);
    return copy;
}

TreeNode *newStmtNode(StmtKind kind, int line)
{
    TreeNode *t = newNode(StmtK, line);
    t->kind.stmt = kind;
    return t;
}

TreeNode *newExpNode(ExpKind kind, int line)
{
    TreeNode *t = newNode(ExpK, line);
    t->kind.exp = kind;
    return t;
}

TreeNode *newDeclNode(DeclKind kind, ExpType type, int line)
{
    TreeNode *t = newNode(DeclK, line);
    t->kind.decl = kind;
    t->type = type;
    return t;
}

TreeNode *appendSibling(TreeNode *list, TreeNode *next)
{
    TreeNode *last;

    if (list == NULL)
        return next;
    last = list;
    while (last->sibling != NULL)
        last = last->sibling;
    last->sibling = next;
    return list;
}

const char *typeName(ExpType type)
{
    switch (type) {
        case Integer:  return "int";
        case IntArray: return "int[]";
        case Void:     return "void";
        case ErrorType: return "erro";
        default:       return "?";
    }
}

static const char *opName(int op)
{
    switch (op) {
        case PLUS:  return "+";
        case MINUS: return "-";
        case TIMES: return "*";
        case OVER:  return "/";
        case LT:    return "<";
        case LE:    return "<=";
        case GT:    return ">";
        case GE:    return ">=";
        case EQ:    return "==";
        case NE:    return "!=";
        default:    return "?";
    }
}

/* nivel de indentacao atual de printTree */
static int indentno = 0;

#define INDENT   indentno += 2
#define UNINDENT indentno -= 2

static void printSpaces(FILE *listing)
{
    int i;
    for (i = 0; i < indentno; i++)
        fputc(' ', listing);
}

static void printNode(FILE *listing, TreeNode *t)
{
    switch (t->nodekind) {
    case DeclK:
        switch (t->kind.decl) {
        case VarK:
            fprintf(listing, "Declaracao de variavel: %s %s\n",
                    typeName(t->type), t->attr.name);
            break;
        case ArrVarK:
            fprintf(listing, "Declaracao de vetor: %s %s[]\n",
                    typeName(t->type), t->attr.name);
            break;
        case FunK:
            fprintf(listing, "Declaracao de funcao: %s %s\n",
                    typeName(t->type), t->attr.name);
            break;
        case ParamK:
            fprintf(listing, "Parametro: %s %s\n",
                    typeName(t->type), t->attr.name);
            break;
        case ArrParamK:
            fprintf(listing, "Parametro vetor: %s %s[]\n",
                    typeName(t->type), t->attr.name);
            break;
        }
        break;
    case StmtK:
        switch (t->kind.stmt) {
        case CompoundK: fprintf(listing, "Bloco\n");  break;
        case IfK:       fprintf(listing, "If\n");     break;
        case WhileK:    fprintf(listing, "While\n");  break;
        case ReturnK:   fprintf(listing, "Return\n"); break;
        }
        break;
    case ExpK:
        switch (t->kind.exp) {
        case AssignK:
            fprintf(listing, "Atribuicao: =\n");
            break;
        case OpK:
            fprintf(listing, "Op: %s\n", opName(t->attr.op));
            break;
        case ConstK:
            fprintf(listing, "Const: %d\n", t->attr.val);
            break;
        case IdK:
            fprintf(listing, "Id: %s\n", t->attr.name);
            break;
        case ArrIdK:
            fprintf(listing, "Vetor: %s\n", t->attr.name);
            break;
        case CallK:
            fprintf(listing, "Chamada: %s\n", t->attr.name);
            break;
        }
        break;
    }
}

void printTree(FILE *listing, TreeNode *tree)
{
    int i;

    INDENT;
    while (tree != NULL) {
        printSpaces(listing);
        printNode(listing, tree);
        for (i = 0; i < MAXCHILDREN; i++)
            printTree(listing, tree->child[i]);
        tree = tree->sibling;
    }
    UNINDENT;
}

static int hasName(const TreeNode *t)
{
    if (t->nodekind == DeclK)
        return 1;
    if (t->nodekind == ExpK)
        return t->kind.exp == IdK || t->kind.exp == ArrIdK ||
               t->kind.exp == CallK;
    return 0;
}

void freeTree(TreeNode *tree)
{
    while (tree != NULL) {
        TreeNode *next = tree->sibling;
        int i;

        for (i = 0; i < MAXCHILDREN; i++)
            freeTree(tree->child[i]);
        if (hasName(tree))
            free(tree->attr.name);
        free(tree);
        tree = next;
    }
}
