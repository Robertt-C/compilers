/* ===========================================================================
 * util.h - funcoes auxiliares da arvore sintatica do compilador C-
 * ===========================================================================
 */
#ifndef UTIL_H
#define UTIL_H

#include "globals.h"

/* criam um no do tipo indicado, sem filhos, na linha 'line' */
TreeNode *newStmtNode(StmtKind kind, int line);
TreeNode *newExpNode(ExpKind kind, int line);
TreeNode *newDeclNode(DeclKind kind, ExpType type, int line);

/* copia uma string para memoria nova */
char *copyString(const char *s);

/* liga 'next' ao fim da lista de irmaos 'list' e devolve o inicio da lista */
TreeNode *appendSibling(TreeNode *list, TreeNode *next);

/* nome de um tipo ("int", "void", "int[]") */
const char *typeName(ExpType type);

/* imprime a arvore com indentacao indicando os filhos */
void printTree(FILE *listing, TreeNode *tree);

/* libera a arvore inteira */
void freeTree(TreeNode *tree);

#endif
