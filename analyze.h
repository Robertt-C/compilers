/* ===========================================================================
 * analyze.h - analisador semantico do compilador C-
 * ===========================================================================
 */
#ifndef ANALYZE_H
#define ANALYZE_H

#include <stdio.h>

#include "globals.h"

/* Constroi a tabela de simbolos percorrendo a arvore em pre-ordem.
 * Acusa identificadores nao declarados, declaracoes repetidas no mesmo
 * escopo, variaveis void e a ausencia de 'void main(void)' no fim.      */
void buildSymtab(TreeNode *syntaxTree);

/* Checa os tipos percorrendo a arvore em pos-ordem (deve ser chamada
 * depois de buildSymtab).                                               */
void typeCheck(TreeNode *syntaxTree);

/* Imprime os erros semanticos encontrados, em ordem de linha, e devolve
 * quantos foram.                                                        */
int reportSemanticErrors(FILE *listing);

/* Libera a tabela de simbolos e as declaracoes de input() e output(). */
void freeAnalysis(void);

#endif
