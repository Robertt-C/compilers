/* ===========================================================================
 * parser.c - analisador sintatico descendente recursivo
 *
 *   expresion -> termo { (+ | -) termo }
 *   termo     -> fator { (* | /) fator }
 *   fator     -> ( expresion ) | NUM
 * ===========================================================================
 */

#include "parser.h"
#include "scan.h"

static TokenType lookahead;
static int parserError;

static void expresion(void);
static void termo(void);
static void fator(void);

static void nextToken(void)
{
    lookahead = getToken();
}

static void error(const char *message)
{
    if (parserError)
        return;

    parserError = 1;
    if (lookahead != ERROR) {
        fprintf(stderr, "ERRO SINTATICO: %s (encontrado \"%s\", linha %d)\n",
                message, tokenString, lineno);
    }
}

static void eat(TokenType token)
{
    if (lookahead == token) {
        nextToken();
    } else {
        error("token inesperado");
    }
}

static void expresion(void)
{
    termo();

    while (lookahead == PLUS || lookahead == MINUS) {
        eat(lookahead);
        termo();
    }
}

static void termo(void)
{
    fator();

    while (lookahead == TIMES || lookahead == OVER) {
        eat(lookahead);
        fator();
    }
}

static void fator(void)
{
    switch (lookahead) {
        case NUM:
            eat(NUM);
            break;

        case LPAREN:
            eat(LPAREN);
            expresion();
            eat(RPAREN);
            break;

        default:
            error("esperado NUM ou (");
            break;
    }
}

int parseExpression(void)
{
    parserError = 0;
    nextToken();
    expresion();

    if (lookahead != ENDFILE && lookahead != ERROR) {
        error("tokens apos o fim da expressao");
    }

    if (parserError || lookahead == ERROR) {
        return 1;
    }

    return 0;
}
