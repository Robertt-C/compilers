#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "symtab.h"

#define SIZE 211
#define SHIFT 4

typedef struct LineListRec {
    int lineno;
    struct LineListRec *next;
} *LineList;

typedef struct BucketListRec {
    char *name;
    char *type;
    char *scope;
    LineList lines;
    int memloc;
    struct BucketListRec *next;
} *BucketList;

static BucketList hashTable[SIZE];
static int nextLocation;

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
    void *memory = malloc(size);

    if (memory == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    return memory;
}

static char *copyName(const char *name)
{
    size_t length = strlen(name) + 1;
    char *copy = checkedMalloc(length);

    memcpy(copy, name, length);
    return copy;
}

void st_insert(const char *name, const char *type, const char *scope,
               int lineno)
{
    int bucket = hash(name);
    BucketList entry = hashTable[bucket];
    LineList line;

    while (entry != NULL &&
           (strcmp(name, entry->name) != 0 ||
            strcmp(scope, entry->scope) != 0))
        entry = entry->next;

    if (entry == NULL) {
        entry = checkedMalloc(sizeof(*entry));
        entry->name = copyName(name);
        entry->type = copyName(type);
        entry->scope = copyName(scope);
        entry->lines = NULL;
        entry->memloc = nextLocation++;
        entry->next = hashTable[bucket];
        hashTable[bucket] = entry;
    }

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

int st_lookup(const char *name, const char *scope)
{
    BucketList entry = hashTable[hash(name)];

    while (entry != NULL &&
           (strcmp(name, entry->name) != 0 ||
            strcmp(scope, entry->scope) != 0))
        entry = entry->next;
    return entry == NULL ? -1 : entry->memloc;
}

void printSymTab(FILE *listing)
{
    int bucket;

    fprintf(listing, "Name           Type           Scope          Location   Line\n");
    fprintf(listing, "-------------  -------------  -------------  --------   ----\n");
    for (bucket = 0; bucket < SIZE; ++bucket) {
        BucketList entry = hashTable[bucket];

        while (entry != NULL) {
            LineList line = entry->lines;
            fprintf(listing, "%-14s %-14s %-14s %-8d  ",
                    entry->name, entry->type, entry->scope, entry->memloc);
            while (line != NULL) {
                fprintf(listing, "%4d ", line->lineno);
                line = line->next;
            }
            fprintf(listing, "\n");
            entry = entry->next;
        }
    }
}
