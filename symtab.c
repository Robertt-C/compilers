/* ===========================================================================
 * symtab.c - tabela de simbolos do compilador C-
 *
 * Tabela hash encadeada (como no TINY), uma por escopo. Cada escopo aponta
 * para o escopo que o envolve, formando a cadeia percorrida por st_lookup.
 * ===========================================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symtab.h"
#include "util.h"

#define SIZE 211
#define SHIFT 4

typedef struct ScopeRec {
    char *name;
    BucketList hashTable[SIZE];
    struct ScopeRec *parent;    /* escopo que envolve este          */
    struct ScopeRec *nextAll;   /* lista de todos os escopos criados */
} *Scope;

static Scope current;           /* escopo atual                      */
static Scope allScopes;         /* todos os escopos, para liberar    */
static int depth;               /* escopos abertos                   */

static BucketList firstEntry;   /* entradas em ordem de insercao     */
static BucketList lastEntry;

static int hash(const char *key)
{
    int value = 0;

    while (*key != '\0') {
        value = ((value << SHIFT) + (unsigned char)*key++) % SIZE;
    }
    return value;
}

static void *checkedMalloc(size_t size)
{
    void *memory = calloc(1, size);

    if (memory == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    return memory;
}

void st_enterScope(const char *name)
{
    Scope scope = checkedMalloc(sizeof(*scope));

    scope->name = copyString(name);
    scope->parent = current;
    scope->nextAll = allScopes;
    allScopes = scope;
    current = scope;
    depth++;
}

void st_exitScope(void)
{
    if (current != NULL) {
        current = current->parent;
        depth--;
    }
}

int st_depth(void)
{
    return depth;
}

const char *st_scopeName(void)
{
    return current == NULL ? "global" : current->name;
}

static BucketList findIn(Scope scope, const char *name)
{
    BucketList entry = scope->hashTable[hash(name)];

    while (entry != NULL && strcmp(name, entry->name) != 0)
        entry = entry->next;
    return entry;
}

void st_addLine(BucketList entry, int lineno)
{
    LineList line;

    if (entry == NULL || lineno <= 0)
        return;

    line = checkedMalloc(sizeof(*line));
    line->lineno = lineno;
    line->next = NULL;

    if (entry->lines == NULL) {
        entry->lines = line;
    } else {
        LineList last = entry->lines;
        while (last->next != NULL)
            last = last->next;
        last->next = line;
    }
}

BucketList st_insert(const char *name, TreeNode *decl, int lineno)
{
    int bucket = hash(name);
    BucketList entry;

    if (current == NULL)
        st_enterScope("global");

    entry = checkedMalloc(sizeof(*entry));
    entry->name = copyString(name);
    entry->scope = current->name;
    entry->decl = decl;
    entry->lines = NULL;
    entry->next = current->hashTable[bucket];
    current->hashTable[bucket] = entry;

    entry->nextAll = NULL;
    if (lastEntry == NULL)
        firstEntry = entry;
    else
        lastEntry->nextAll = entry;
    lastEntry = entry;

    st_addLine(entry, lineno);
    return entry;
}

BucketList st_lookup(const char *name)
{
    Scope scope;

    for (scope = current; scope != NULL; scope = scope->parent) {
        BucketList entry = findIn(scope, name);
        if (entry != NULL)
            return entry;
    }
    return NULL;
}

BucketList st_lookupCurrent(const char *name)
{
    return current == NULL ? NULL : findIn(current, name);
}

static const char *categoryName(const TreeNode *decl)
{
    switch (decl->kind.decl) {
        case VarK:      return "variavel";
        case ArrVarK:   return "vetor";
        case FunK:      return "funcao";
        case ParamK:    return "parametro";
        case ArrParamK: return "param. vetor";
        default:        return "?";
    }
}

void printSymTab(FILE *listing)
{
    BucketList entry;

    fprintf(listing, "%-14s %-13s %-5s %-14s %s\n",
            "Nome", "Categoria", "Tipo", "Escopo", "Linhas");
    fprintf(listing, "%-14s %-13s %-5s %-14s %s\n",
            "-------------", "------------", "----", "-------------",
            "------");
    for (entry = firstEntry; entry != NULL; entry = entry->nextAll) {
        LineList line;

        fprintf(listing, "%-14s %-13s %-5s %-14s",
                entry->name, categoryName(entry->decl),
                typeName(entry->decl->type), entry->scope);
        for (line = entry->lines; line != NULL; line = line->next)
            fprintf(listing, " %d", line->lineno);
        fprintf(listing, "\n");
    }
}

void st_free(void)
{
    while (firstEntry != NULL) {
        BucketList next = firstEntry->nextAll;
        LineList line = firstEntry->lines;

        while (line != NULL) {
            LineList nextLine = line->next;
            free(line);
            line = nextLine;
        }
        free(firstEntry->name);
        free(firstEntry);
        firstEntry = next;
    }
    lastEntry = NULL;

    while (allScopes != NULL) {
        Scope next = allScopes->nextAll;
        free(allScopes->name);
        free(allScopes);
        allScopes = next;
    }
    current = NULL;
    depth = 0;
}
