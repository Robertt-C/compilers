/* ===========================================================================
 * globals.h - definicoes compartilhadas por todos os modulos do compilador C-
 * ===========================================================================
 */
#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern FILE *source;   /* arquivo com o programa C- sendo compilado */
extern int   lineno;   /* linha atual do arquivo fonte              */

#endif
