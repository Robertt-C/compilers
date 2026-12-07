/* ===========================================================================
 * cminus.l - especificacao flex do scanner da linguagem C-
 *
 * Gera lex.yy.c com:  flex cminus.l
 * ===========================================================================
 */
%{
#include <errno.h>
#include <limits.h>

#include "scan.h"

/* lexema do ultimo token (declarado em scan.h) */
char tokenString[MAXTOKENLEN + 1];

/* dados do ultimo erro lexico, preenchidos pelas regras e usados em getToken */
static const char *lexemaErro;
static int         linhaErro;
%}

%option noyywrap
%option nounput

digito  [0-9]
letra   [a-zA-Z]

%%

"else"      { return ELSE;   }
"if"        { return IF;     }
"int"       { return INT;    }
"return"    { return RETURN; }
"void"      { return VOID;   }
"while"     { return WHILE;  }

{letra}+    {
                yylval.identifier.name = malloc((size_t)yyleng + 1);
                if (yylval.identifier.name == NULL) {
                    perror("malloc");
                    exit(EXIT_FAILURE);
                }
                memcpy(yylval.identifier.name, yytext, (size_t)yyleng);
                yylval.identifier.name[yyleng] = '\0';
                yylval.identifier.line = lineno;
                return ID;
            }
{digito}+   {
                /* Um NUM maior que o maior int (2147483647) nao cabe no
                 * valor do token: e erro lexico, em vez de virar outro
                 * numero em silencio.                                   */
                long valor;

                errno = 0;
                valor = strtol(yytext, NULL, 10);
                if (errno == ERANGE || valor > INT_MAX) {
                    lexemaErro = yytext;
                    linhaErro  = lineno;
                    return ERROR;
                }
                yylval.number = (int)valor;
                return NUM;
            }

"+"         { return PLUS;  }
"-"         { return MINUS; }
"*"         { return TIMES; }
"/"         { return OVER;  }

"<="        { return LE; }
"<"         { return LT; }
">="        { return GE; }
">"         { return GT; }
"=="        { return EQ; }
"!="        { return NE; }

"="         { return ASSIGN; }
";"         { return SEMI;   }
","         { return COMMA;  }

"("         { return LPAREN;   }
")"         { return RPAREN;   }
"["         { return LBRACKET; }
"]"         { return RBRACKET; }
"{"         { return LBRACE;   }
"}"         { return RBRACE;   }

[ \t\r]+    { /* espaco em branco: ignora */ }
\n          { lineno++; }

"/*"        {
              /* Comentario: consome ate encontrar o fechamento.
               * Se o arquivo acabar antes, e erro lexico, reportado na
               * linha em que o comentario foi aberto.                    */
              int inicio   = lineno;
              int anterior = 0;
              int c;
              for (;;) {
                  c = input();
                  if (c == EOF || c == 0) {       /* fim de arquivo */
                      lexemaErro = "/*";
                      linhaErro  = inicio;
                      return ERROR;
                  }
                  if (c == '\n') lineno++;
                  if (anterior == '*' && c == '/') break;
                  anterior = c;
              }
            }

.           {
              /* qualquer caractere que nenhuma regra acima reconheceu */
              lexemaErro = yytext;
              linhaErro  = lineno;
              return ERROR;
            }

%%

/* ---------------------------------------------------------------------------
 * getToken(): unica funcao que o resto do compilador usa para ler tokens.
 * ------------------------------------------------------------------------- */
int getToken(void)
{
    static int primeiraVez = 1;
    int        token;

    if (primeiraVez) {            /* liga o flex ao arquivo aberto no main */
        primeiraVez = 0;
        lineno = 1;
        yyin   = source;
    }

    token = yylex();

    /* posicao do token para o parser (@n nas acoes do bison); no fim do
     * arquivo mantem a linha do ultimo token, pois lineno ja passou dela */
    if (token != ENDFILE)
        yylloc.first_line = yylloc.last_line = lineno;

    if (token == ERROR) {
        strncpy(tokenString, lexemaErro, MAXTOKENLEN);
        tokenString[MAXTOKENLEN] = '\0';
        printf("ERRO LÉXICO: %s LINHA: %d\n", tokenString, linhaErro);
    } else if (token == ENDFILE) {
        strcpy(tokenString, "EOF");
    } else {
        strncpy(tokenString, yytext, MAXTOKENLEN);
        tokenString[MAXTOKENLEN] = '\0';
    }

    return token;
}
