%{
#include <stdio.h>
#include <stdlib.h>

#include "globals.h"
#include "scan.h"
#include "util.h"

void yyerror(const char *message);

#define yylex getToken

static int parseHadError;
static TreeNode *savedTree;   /* raiz da arvore, devolvida por parseProgram */

/* cria um no de operacao binaria: a op b */
static TreeNode *newOpNode(int op, TreeNode *a, TreeNode *b, int line)
{
    TreeNode *t = newExpNode(OpK, line);
    t->attr.op = op;
    t->child[0] = a;
    t->child[1] = b;
    return t;
}
%}

%code requires {
#include "globals.h"

typedef struct {
    char *name;
    int line;
} Identifier;

/* analisa o programa e devolve a arvore em *tree; retorna 0 se nao houve
 * erro lexico nem sintatico                                               */
int parseProgram(TreeNode **tree);
}

%union {
    Identifier identifier;
    int number;
    int op;
    ExpType type;
    TreeNode *node;
}

/* posicoes (@n) dos tokens: usadas para a linha de if, while, return, etc. */
%locations

%token ENDFILE 0
%token ERROR
%token ELSE IF INT RETURN VOID WHILE
%token <identifier> ID
%token <number> NUM
%token PLUS MINUS TIMES OVER
%token LT LE GT GE EQ NE
%token ASSIGN SEMI COMMA
%token LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE

%type <identifier> id
%type <type> tipo_especificador
%type <op> relacional soma mult
%type <node> declaracao_lista declaracao var_declaracao fun_declaracao
%type <node> params param_lista param composto_decl
%type <node> local_declaracoes statement_lista statement
%type <node> expressao_decl selecao_decl iteracao_decl retorno_decl
%type <node> expressao var simples_expressao soma_expressao termo fator
%type <node> ativacao args arg_lista

%nonassoc IF_WITHOUT_ELSE
%nonassoc ELSE

%destructor { free($$.name); } <identifier>
%destructor { freeTree($$); } <node>

%%

programa:
    declaracao_lista { savedTree = $1; endLine = @1.last_line; }
    ;

declaracao_lista:
    declaracao_lista declaracao { $$ = appendSibling($1, $2); }
    | declaracao { $$ = $1; }
    | declaracao_lista error SEMI { yyerrok; $$ = $1; }
    | error SEMI { yyerrok; $$ = NULL; }
    ;

declaracao:
    var_declaracao { $$ = $1; }
    | fun_declaracao { $$ = $1; }
    ;

id:
    ID { $$ = $1; }
    ;

var_declaracao:
    tipo_especificador id SEMI
    {
        $$ = newDeclNode(VarK, $1, $2.line);
        $$->attr.name = $2.name;
    }
    | tipo_especificador id LBRACKET expressao RBRACKET SEMI
    {
        $$ = newDeclNode(ArrVarK, $1, $2.line);
        $$->attr.name = $2.name;
        $$->child[0] = $4;
    }
    ;

tipo_especificador:
    INT { $$ = Integer; }
    | VOID { $$ = Void; }
    ;

fun_declaracao:
    tipo_especificador id LPAREN params RPAREN composto_decl
    {
        $$ = newDeclNode(FunK, $1, $2.line);
        $$->attr.name = $2.name;
        $$->child[0] = $4;
        $$->child[1] = $6;
    }
    ;

params:
    param_lista { $$ = $1; }
    | VOID { $$ = NULL; }
    ;

param_lista:
    param_lista COMMA param { $$ = appendSibling($1, $3); }
    | param { $$ = $1; }
    ;

param:
    tipo_especificador id
    {
        $$ = newDeclNode(ParamK, $1, $2.line);
        $$->attr.name = $2.name;
    }
    | tipo_especificador id LBRACKET RBRACKET
    {
        $$ = newDeclNode(ArrParamK, $1, $2.line);
        $$->attr.name = $2.name;
    }
    ;

composto_decl:
    LBRACE local_declaracoes statement_lista RBRACE
    {
        $$ = newStmtNode(CompoundK, @1.first_line);
        $$->child[0] = $2;
        $$->child[1] = $3;
    }
    ;

local_declaracoes:
    local_declaracoes var_declaracao { $$ = appendSibling($1, $2); }
    | %empty { $$ = NULL; }
    ;

statement_lista:
    statement_lista statement { $$ = appendSibling($1, $2); }
    | %empty { $$ = NULL; }
    ;

statement:
    expressao_decl { $$ = $1; }
    | composto_decl { $$ = $1; }
    | selecao_decl { $$ = $1; }
    | iteracao_decl { $$ = $1; }
    | retorno_decl { $$ = $1; }
    | error SEMI { yyerrok; $$ = NULL; }
    ;

expressao_decl:
    expressao SEMI { $$ = $1; }
    | SEMI { $$ = NULL; }
    ;

selecao_decl:
    IF LPAREN expressao RPAREN statement %prec IF_WITHOUT_ELSE
    {
        $$ = newStmtNode(IfK, @1.first_line);
        $$->child[0] = $3;
        $$->child[1] = $5;
    }
    | IF LPAREN expressao RPAREN statement ELSE statement
    {
        $$ = newStmtNode(IfK, @1.first_line);
        $$->child[0] = $3;
        $$->child[1] = $5;
        $$->child[2] = $7;
    }
    ;

iteracao_decl:
    WHILE LPAREN expressao RPAREN statement
    {
        $$ = newStmtNode(WhileK, @1.first_line);
        $$->child[0] = $3;
        $$->child[1] = $5;
    }
    ;

retorno_decl:
    RETURN SEMI
    {
        $$ = newStmtNode(ReturnK, @1.first_line);
    }
    | RETURN expressao SEMI
    {
        $$ = newStmtNode(ReturnK, @1.first_line);
        $$->child[0] = $2;
    }
    ;

expressao:
    var ASSIGN expressao
    {
        $$ = newExpNode(AssignK, @2.first_line);
        $$->child[0] = $1;
        $$->child[1] = $3;
    }
    | simples_expressao { $$ = $1; }
    ;

var:
    id
    {
        $$ = newExpNode(IdK, $1.line);
        $$->attr.name = $1.name;
    }
    | id LBRACKET expressao RBRACKET
    {
        $$ = newExpNode(ArrIdK, $1.line);
        $$->attr.name = $1.name;
        $$->child[0] = $3;
    }
    ;

simples_expressao:
    soma_expressao relacional soma_expressao
    {
        $$ = newOpNode($2, $1, $3, @2.first_line);
    }
    | soma_expressao { $$ = $1; }
    ;

relacional:
    LE   { $$ = LE; }
    | LT { $$ = LT; }
    | GT { $$ = GT; }
    | GE { $$ = GE; }
    | EQ { $$ = EQ; }
    | NE { $$ = NE; }
    ;

soma_expressao:
    soma_expressao soma termo
    {
        $$ = newOpNode($2, $1, $3, @2.first_line);
    }
    | termo { $$ = $1; }
    ;

soma:
    PLUS    { $$ = PLUS; }
    | MINUS { $$ = MINUS; }
    ;

termo:
    termo mult fator
    {
        $$ = newOpNode($2, $1, $3, @2.first_line);
    }
    | fator { $$ = $1; }
    ;

mult:
    TIMES  { $$ = TIMES; }
    | OVER { $$ = OVER; }
    ;

fator:
    LPAREN expressao RPAREN { $$ = $2; }
    | var { $$ = $1; }
    | ativacao { $$ = $1; }
    | NUM
    {
        $$ = newExpNode(ConstK, @1.first_line);
        $$->attr.val = $1;
    }
    ;

ativacao:
    id LPAREN args RPAREN
    {
        $$ = newExpNode(CallK, $1.line);
        $$->attr.name = $1.name;
        $$->child[0] = $3;
    }
    ;

args:
    arg_lista { $$ = $1; }
    | %empty { $$ = NULL; }
    ;

arg_lista:
    arg_lista COMMA expressao { $$ = appendSibling($1, $3); }
    | expressao { $$ = $1; }
    ;

%%

int parseProgram(TreeNode **tree)
{
    int status;

    parseHadError = 0;
    savedTree = NULL;
    status = yyparse();
    *tree = savedTree;
    return parseHadError ? 1 : status;
}

void yyerror(const char *message)
{
    (void)message;
    parseHadError = 1;
    if (yychar == ERROR)
        return;

    printf("ERRO SINTÁTICO: %s LINHA: %d\n", tokenString,
           yychar == ENDFILE ? yylloc.first_line : lineno);
}
