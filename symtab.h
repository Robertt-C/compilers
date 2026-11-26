#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdio.h>

void st_insert(const char *name, const char *type, const char *scope,
               int lineno);
int st_lookup(const char *name, const char *scope);
void printSymTab(FILE *listing);

#endif
