%{
#include <stdio.h>
#include <stdlib.h>

#include "globals.h"
#include "scan.h"
#include "symtab.h"

void yyerror(const char *message);

#define yylex getToken

static const char *currentScope = "global";
static int parseHadError;

static void recordSymbol(const Identifier *identifier, int type,
                         int isArray, int isFunction, const char *scope)
{
    char typeName[32];
    const char *baseType = type == TYPE_INT ? "int" : "void";

    snprintf(typeName, sizeof(typeName), "%s%s%s", baseType,
             isArray ? "[]" : "", isFunction ? " function" : "");
    st_insert(identifier->name, typeName, scope, identifier->line);
}
%}

%code requires {
#include "globals.h"

typedef struct {
    char *name;
    int line;
} Identifier;

enum {
    TYPE_INT,
    TYPE_VOID
};

int parseProgram(void);
}

%union {
    Identifier identifier;
    int number;
    int type;
}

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

%nonassoc IF_WITHOUT_ELSE
%nonassoc ELSE

%destructor { free($$.name); } <identifier>

%%

programa:
    declaracao_lista
    ;

declaracao_lista:
    declaracao_lista declaracao
    | declaracao
    | declaracao_lista error SEMI { yyerrok; }
    | error SEMI { yyerrok; }
    ;

declaracao:
    var_declaracao
    | fun_declaracao
    ;

id:
    ID
    {
        $$ = $1;
    }
    ;

var_declaracao:
    tipo_especificador id
    {
        recordSymbol(&$2, $1, 0, 0, currentScope);
        free($2.name);
    }
    SEMI
    | tipo_especificador id LBRACKET expressao RBRACKET
    {
        recordSymbol(&$2, $1, 1, 0, currentScope);
        free($2.name);
    }
    SEMI
    ;

tipo_especificador:
    INT { $$ = TYPE_INT; }
    | VOID { $$ = TYPE_VOID; }
    ;

fun_declaracao:
    tipo_especificador id
    {
        recordSymbol(&$2, $1, 0, 1, "global");
        currentScope = $2.name;
    }
    LPAREN params RPAREN composto_decl
    {
        currentScope = "global";
        free($2.name);
    }
    ;

params:
    param_lista
    | VOID
    ;

param_lista:
    param_lista COMMA param
    | param
    ;

param:
    tipo_especificador id
    {
        recordSymbol(&$2, $1, 0, 0, currentScope);
        free($2.name);
    }
    | tipo_especificador id LBRACKET RBRACKET
    {
        recordSymbol(&$2, $1, 1, 0, currentScope);
        free($2.name);
    }
    ;

composto_decl:
    LBRACE local_declaracoes statement_lista RBRACE
    ;

local_declaracoes:
    local_declaracoes var_declaracao
    | %empty
    ;

statement_lista:
    statement_lista statement
    | %empty
    ;

statement:
    expressao_decl
    | composto_decl
    | selecao_decl
    | iteracao_decl
    | retorno_decl
    | error SEMI { yyerrok; }
    ;

expressao_decl:
    expressao SEMI
    | SEMI
    ;

selecao_decl:
    IF LPAREN expressao RPAREN statement %prec IF_WITHOUT_ELSE
    | IF LPAREN expressao RPAREN statement ELSE statement
    ;

iteracao_decl:
    WHILE LPAREN expressao RPAREN statement
    ;

retorno_decl:
    RETURN SEMI
    | RETURN expressao SEMI
    ;

expressao:
    var ASSIGN expressao
    | simples_expressao
    ;

var:
    id { free($1.name); }
    | id LBRACKET expressao RBRACKET { free($1.name); }
    ;

simples_expressao:
    soma_expressao relacional soma_expressao
    | soma_expressao
    ;

relacional:
    LE
    | LT
    | GT
    | GE
    | EQ
    | NE
    ;

soma_expressao:
    soma_expressao soma termo
    | termo
    ;

soma:
    PLUS
    | MINUS
    ;

termo:
    termo mult fator
    | fator
    ;

mult:
    TIMES
    | OVER
    ;

fator:
    LPAREN expressao RPAREN
    | var
    | ativacao
    | NUM
    ;

ativacao:
    id LPAREN args RPAREN { free($1.name); }
    ;

args:
    arg_lista
    | %empty
    ;

arg_lista:
    arg_lista COMMA expressao
    | expressao
    ;

%%

int parseProgram(void)
{
    int status;

    parseHadError = 0;
    status = yyparse();
    return parseHadError ? 1 : status;
}

void yyerror(const char *message)
{
    (void)message;
    parseHadError = 1;
    if (yychar == ERROR)
        return;

    fprintf(stderr, "ERRO SINTÁTICO: %s LINHA: %d\n", tokenString, lineno);
}
