# Compilador C-

O parser Bison reconhece a gramatica C- definida em `parser.y`. O scanner
Flex fornece os tokens, e a tabela hash de `symtab.c` registra identificador,
tipo, escopo, localizacao e linha de declaracao.

As acoes do parser constroem a arvore sintatica (estrutura `TreeNode` em
`globals.h`, funcoes de criacao e `printTree` em `util.c`). Ao final de uma
compilacao sem erros, o compilador imprime a arvore e a tabela de simbolos.

```sh
make
./cminus testes/mdc.cm
make teste
```

O modo `--scan` continua disponivel para inspecionar os tokens:

```sh
./cminus --scan testes/mdc.cm
```

Os testes adicionais cobrem operadores e tokens em `testes/lexer-parser.cm`,
fluxo de controle e vetores em `testes/control-flow.cm`, e recuperacao apos
multiplos erros em `testes/syntax-error.cm`.
