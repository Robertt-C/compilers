/* ===========================================================================
 * main.c - programa principal do compilador C-
 *
 * Nesta etapa ele apenas testa o scanner: chama getToken() ate o fim do
 * arquivo e imprime cada token. Quando o parser existir, este laco sera
 * substituido pela chamada do parser.
 *
 * Uso: ./cminus programa.cm
 * ===========================================================================
 */
#include "globals.h"
#include "scan.h"

/* variaveis globais declaradas em globals.h */
FILE *source;
int   lineno = 1;

/* nome de cada token, para o rastreio do scanner */
static const char *nomeToken(TokenType t)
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
    TokenType token;

    if (argc != 2) {
        fprintf(stderr, "Uso: %s <arquivo.cm>\n", argv[0]);
        return 1;
    }

    source = fopen(argv[1], "r");
    if (source == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir o arquivo %s\n", argv[1]);
        return 1;
    }

    /* rastreio do scanner: linha, token e lexema */
    do {
        token = getToken();
        if (token != ERROR)       /* o erro ja foi impresso por getToken() */
            printf("%4d: %-9s %s\n", lineno, nomeToken(token), tokenString);
    } while (token != ENDFILE);

    fclose(source);
    return 0;
}
