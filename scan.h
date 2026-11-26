/* ===========================================================================
 * scan.h - interface do scanner (analisador lexico) do compilador C-
 * ===========================================================================
 */
#ifndef SCAN_H
#define SCAN_H

#include "globals.h"
#include "parser.h"

/* tamanho maximo de um lexema */
#define MAXTOKENLEN 64

/* lexema do ultimo token devolvido por getToken() */
extern char tokenString[MAXTOKENLEN + 1];

/* Devolve o proximo token do arquivo 'source'.
 * Em caso de erro lexico, imprime a mensagem e devolve ERROR.
 * No fim do arquivo devolve ENDFILE.                                      */
int getToken(void);

#endif
