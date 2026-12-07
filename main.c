/* ===========================================================================
 * main.c - programa principal do compilador C-
 *
 * Fases: analise lexica e sintatica (parser Bison, que constroi a arvore
 * sintatica) e, se nao houver erro nelas, analise semantica (analyze.c).
 * No fim sao impressos os erros semanticos, a arvore e a tabela de simbolos.
 * A opcao --scan preserva o rastreio do scanner.
 *
 * Uso: ./cminus programa.cm
 * ===========================================================================
 */
#include "globals.h"
#include "analyze.h"
#include "parser.h"
#include "scan.h"
#include "symtab.h"
#include "util.h"

/* variaveis globais declaradas em globals.h */
FILE *source;
int   lineno = 1;
int   endLine = 1;

/* nome de cada token, para o rastreio do scanner */
static const char *nomeToken(int t)
{
    switch (t) {
        case ENDFILE:  return "ENDFILE";
        case ERROR:    return "ERROR";
        case ELSE:     return "ELSE";
        case IF:       return "IF";
        case INT:      return "INT";
        case RETURN:   return "RETURN";
        case VOID:     return "VOID";
        case WHILE:    return "WHILE";
        case ID:       return "ID";
        case NUM:      return "NUM";
        case PLUS:     return "PLUS";
        case MINUS:    return "MINUS";
        case TIMES:    return "TIMES";
        case OVER:     return "OVER";
        case LT:       return "LT";
        case LE:       return "LE";
        case GT:       return "GT";
        case GE:       return "GE";
        case EQ:       return "EQ";
        case NE:       return "NE";
        case ASSIGN:   return "ASSIGN";
        case SEMI:     return "SEMI";
        case COMMA:    return "COMMA";
        case LPAREN:   return "LPAREN";
        case RPAREN:   return "RPAREN";
        case LBRACKET: return "LBRACKET";
        case RBRACKET: return "RBRACKET";
        case LBRACE:   return "LBRACE";
        case RBRACE:   return "RBRACE";
        default:       return "DESCONHECIDO";
    }
}

int main(int argc, char *argv[])
{
    int token;
    int scanOnly = 0;
    int lexError = 0;
    int parseError = 0;

    if (argc == 3 && strcmp(argv[1], "--scan") == 0)
        scanOnly = 1;
    else if (argc != 2) {
        fprintf(stderr, "Uso: %s [--scan] <arquivo.cm>\n", argv[0]);
        return 1;
    }

    if (scanOnly) {
        source = fopen(argv[2], "r");
    } else {
        source = fopen(argv[1], "r");
    }

    if (source == NULL) {
        if (scanOnly) {
            fprintf(stderr, "Erro: nao foi possivel abrir o arquivo %s\n",
                    argv[2]);
        } else {
            fprintf(stderr, "Erro: nao foi possivel abrir o arquivo %s\n",
                    argv[1]);
        }
        return 1;
    }

    if (scanOnly) {
        /* rastreio do scanner: linha, token e lexema */
        do {
            token = getToken();
            if (token == ERROR)
                lexError = 1;         /* a mensagem ja saiu em getToken */
            else
                printf("%4d: %-9s %s\n", lineno, nomeToken(token), tokenString);
            if (token == ID)
                free(yylval.identifier.name);
        } while (token != ENDFILE);
    } else {
        TreeNode *syntaxTree = NULL;

        parseError = parseProgram(&syntaxTree);
        if (parseError == 0) {
            int semanticErrors;

            buildSymtab(syntaxTree);
            typeCheck(syntaxTree);
            semanticErrors = reportSemanticErrors(stdout);

            printf("\nArvore sintatica:\n");
            printTree(stdout, syntaxTree);
            printf("\nTabela de simbolos:\n");
            printSymTab(stdout);

            if (semanticErrors > 0) {
                printf("\n%d erro(s) semantico(s) encontrado(s).\n",
                       semanticErrors);
                parseError = 1;
            } else {
                printf("\nPrograma valido: nenhum erro encontrado.\n");
            }
            freeAnalysis();
        } else {
            printf("\nCompilacao interrompida por erro(s) lexico(s) ou "
                   "sintatico(s): a analise semantica, a arvore e a tabela "
                   "de simbolos nao sao geradas.\n");
        }
        freeTree(syntaxTree);
    }

    fclose(source);

    /* codigo de saida: 1 se houve erro (no --scan, erro lexico), 0 se nao */
    if (scanOnly) {
        return lexError;
    }

    return parseError;
}
