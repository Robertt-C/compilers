%{
#include <stdio.h>

#include "globals.h"
#include "scan.h"

void yyerror(const char *message);

#define yylex getToken

%}

%code requires {
#include "globals.h"

int parseExpression(void);
}

%token ENDFILE 0
%token ERROR
%token ELSE IF INT RETURN VOID WHILE
%token ID NUM
%token PLUS MINUS TIMES OVER
%token LT LE GT GE EQ NE
%token ASSIGN SEMI COMMA
%token LPAREN RPAREN LBRACKET RBRACKET LBRACE RBRACE

%%

input:
    expression ENDFILE
    ;

expression:
    term
    | expression PLUS term
    | expression MINUS term
    ;

term:
    factor
    | term TIMES factor
    | term OVER factor
    ;

factor:
    NUM
    | LPAREN expression RPAREN
    ;

%%

int parseExpression(void)
{
    return yyparse();
}

void yyerror(const char *message)
{
    if (yychar == ERROR)
        return;

    fprintf(stderr, "ERRO SINTATICO: %s (encontrado \"%s\", linha %d)\n",
            message, tokenString, lineno);
}
