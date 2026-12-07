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
extern int   endLine;  /* linha do ultimo token do programa         */

/* ===========================================================================
 * Arvore sintatica (mesma ideia do TINY, adaptada para o C-)
 *
 * Cada no tem ate MAXCHILDREN filhos e um ponteiro 'sibling' que encadeia
 * listas: declaracoes, parametros, comandos de um bloco e argumentos.
 *
 * Declaracoes (DeclK)
 *   VarK       int x;          attr.name = "x"
 *   ArrVarK    int x[10];      attr.name = "x", child[0] = tamanho
 *   FunK       int f(...) {}   attr.name = "f", child[0] = parametros,
 *                              child[1] = corpo (CompoundK)
 *   ParamK     int x           attr.name = "x"
 *   ArrParamK  int x[]         attr.name = "x"
 *   (o tipo declarado, int ou void, fica no campo 'type')
 *
 * Comandos (StmtK)
 *   CompoundK  { ... }         child[0] = declaracoes locais,
 *                              child[1] = lista de comandos
 *   IfK                        child[0] = teste, child[1] = entao,
 *                              child[2] = senao (opcional)
 *   WhileK                     child[0] = teste, child[1] = corpo
 *   ReturnK                    child[0] = expressao (opcional)
 *
 * Expressoes (ExpK)
 *   AssignK    v = e           child[0] = variavel, child[1] = expressao
 *   OpK        a op b          attr.op = token do operador,
 *                              child[0] = a, child[1] = b
 *   ConstK     10              attr.val = 10
 *   IdK        x               attr.name = "x"
 *   ArrIdK     x[i]            attr.name = "x", child[0] = indice
 *   CallK      f(a, b)         attr.name = "f", child[0] = argumentos
 * ===========================================================================
 */
typedef enum { StmtK, ExpK, DeclK } NodeKind;
typedef enum { CompoundK, IfK, WhileK, ReturnK } StmtKind;
typedef enum { AssignK, OpK, ConstK, IdK, ArrIdK, CallK } ExpKind;
typedef enum { VarK, ArrVarK, FunK, ParamK, ArrParamK } DeclKind;

/* tipos da linguagem: usados nas declaracoes e na checagem de tipos.
 * ErrorType so aparece em expressoes: e o tipo de um nome que ja gerou erro
 * (nao declarado, ou funcao usada como valor), para que esse erro nao gere
 * outros em cascata                                                        */
typedef enum { Void, Integer, IntArray, ErrorType } ExpType;

#define MAXCHILDREN 3

typedef struct treeNode {
    struct treeNode *child[MAXCHILDREN];
    struct treeNode *sibling;
    int lineno;
    NodeKind nodekind;
    union {
        StmtKind stmt;
        ExpKind  exp;
        DeclKind decl;
    } kind;
    union {
        int   op;     /* OpK: token do operador           */
        int   val;    /* ConstK: valor da constante       */
        char *name;   /* identificadores, chamadas, decls */
    } attr;
    ExpType type;     /* DeclK: tipo declarado; ExpK: tipo calculado */
    struct treeNode *decl;  /* IdK, ArrIdK, CallK: declaracao a que o nome
                               se refere (preenchido pelo analisador)      */
} TreeNode;

#endif
