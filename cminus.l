/* ===========================================================================
 * cminus.l - especificacao flex do scanner da linguagem C-
 *
 * Gera lex.yy.c com:  flex cminus.l
 * ===========================================================================
 */
%{
#include "globals.h"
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

{letra}+    { return ID;  }
{digito}+   { return NUM; }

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
TokenType getToken(void)
{
    static int primeiraVez = 1;
    TokenType  token;

    if (primeiraVez) {            /* liga o flex ao arquivo aberto no main */
        primeiraVez = 0;
        lineno = 1;
        yyin   = source;
    }

    token = (TokenType) yylex();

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
