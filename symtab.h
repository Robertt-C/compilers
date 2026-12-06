/* ===========================================================================
 * symtab.h - tabela de simbolos do compilador C-
 *
 * Uma tabela hash por escopo, encadeadas do escopo mais interno ate o
 * global (livro do dragao, secao 2.7.1). A busca percorre a cadeia, o que
 * implementa a regra do aninhamento mais proximo: uma declaracao local
 * esconde uma global de mesmo nome.
 *
 * Os escopos nao sao destruidos ao sair deles: todas as entradas ficam
 * guardadas para a impressao da tabela no fim da compilacao.
 * ===========================================================================
 */
#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdio.h>

#include "globals.h"

/* linhas do programa em que o identificador aparece */
typedef struct LineListRec {
    int lineno;
    struct LineListRec *next;
} *LineList;

/* uma entrada da tabela: um identificador declarado */
typedef struct BucketListRec {
    char *name;
    const char *scope;              /* nome da funcao, ou "global"       */
    TreeNode *decl;                 /* no da declaracao na arvore        */
    LineList lines;                 /* declaracao e usos                 */
    struct BucketListRec *next;     /* proximo na mesma posicao do hash  */
    struct BucketListRec *nextAll;  /* proximo na ordem de insercao      */
} *BucketList;

/* abre um escopo novo dentro do atual; 'name' e o nome mostrado na tabela */
void st_enterScope(const char *name);

/* volta para o escopo que envolve o atual */
void st_exitScope(void);

/* numero de escopos abertos (global = 1) */
int st_depth(void);

/* nome do escopo atual */
const char *st_scopeName(void);

/* insere 'name' no escopo atual; lineno <= 0 nao e registrada */
BucketList st_insert(const char *name, TreeNode *decl, int lineno);

/* procura 'name' do escopo atual ate o global; NULL se nao achar */
BucketList st_lookup(const char *name);

/* procura 'name' apenas no escopo atual; NULL se nao achar */
BucketList st_lookupCurrent(const char *name);

/* registra mais uma linha de uso do identificador */
void st_addLine(BucketList entry, int lineno);

/* imprime todas as entradas, na ordem em que foram declaradas */
void printSymTab(FILE *listing);

/* libera toda a tabela */
void st_free(void);

#endif
