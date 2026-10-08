/* ===========================================================================
 * globals.h - definicoes compartilhadas por todos os modulos do compilador C-
 * ===========================================================================
 */
#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Um codigo para cada token da linguagem C- (apendice A.1).
 * ENDFILE vale 0 porque e o valor que o yylex() devolve no fim do arquivo
 * (e tambem o que o bison espera).
 * Quando o parser for feito com bison, este enum sera substituido pelos
 * %token do arquivo .y; o resto do scanner nao muda.                      */
typedef enum {
    /* controle */
    ENDFILE = 0, ERROR,
    /* palavras-chave */
    ELSE, IF, INT, RETURN, VOID, WHILE,
    /* tokens com varios lexemas */
    ID, NUM,
    /* operadores aritmeticos:  +  -  *  /  */
    PLUS, MINUS, TIMES, OVER,
    /* operadores relacionais:  <  <=  >  >=  ==  !=  */
    LT, LE, GT, GE, EQ, NE,
    /* atribuicao e pontuacao:  =  ;  ,  */
    ASSIGN, SEMI, COMMA,
    /* agrupadores:  (  )  [  ]  {  }  */
    LPAREN, RPAREN, LBRACKET, RBRACKET, LBRACE, RBRACE
} TokenType;

extern FILE *source;   /* arquivo com o programa C- sendo compilado */
extern int   lineno;   /* linha atual do arquivo fonte              */

#endif
