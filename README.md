# Compilador C-

Compilador para a linguagem C- (apendice A do Louden), com analise lexica,
sintatica e semantica. A geracao de codigo intermediario (opcional) nao foi
feita.

| Fase | Arquivos |
|---|---|
| Analisador lexico (Flex) | `cminus.l` |
| Analisador sintatico (Bison) e arvore sintatica | `parser.y`, `util.c`, `globals.h` |
| Tabela de simbolos | `symtab.c` |
| Analisador semantico | `analyze.c` |

## Como funciona

1. O scanner fornece os tokens e acusa `ERRO LÉXICO`.
2. As acoes do parser constroem a arvore sintatica (`TreeNode` em
   `globals.h`) e acusam `ERRO SINTÁTICO`.
3. Se nao houve erro lexico nem sintatico, `analyze.c` percorre a arvore duas
   vezes, como no compilador TINY:
   - `buildSymtab` (pre-ordem) monta a tabela de simbolos, com um escopo por
     funcao e por bloco aninhado (tabelas encadeadas, livro do dragao 2.7.1),
     e acusa nomes nao declarados ou declarados duas vezes no mesmo escopo;
   - `typeCheck` (pos-ordem) calcula o tipo de cada expressao e confere
     atribuicoes, operacoes, chamadas, indices, condicoes e retornos.
4. O compilador imprime os `ERRO SEMÂNTICO` em ordem de linha, a arvore
   sintatica e a tabela de simbolos (nome, categoria, tipo, escopo e linhas).

As funcoes `input()` e `output()` sao predefinidas no escopo global, e `main`
pode ser chamada antes de sua declaracao. A ultima declaracao do programa deve
ser `void main(void)`.

Limitacao conhecida: uma chamada a `main` feita antes da declaracao de `main`
e aceita, mas a linha dessa chamada nao aparece na coluna "Linhas" da tabela
de simbolos, porque `main` ainda nao tem entrada na tabela nesse ponto.

## Uso

```sh
make
./cminus testes/mdc.cm
make teste
```

O modo `--scan` continua disponivel para inspecionar os tokens:

```sh
./cminus --scan testes/mdc.cm
```

## Testes

- Programas validos: `mdc.cm`, `sort.cm`, `lexer-parser.cm` (todos os
  operadores), `control-flow.cm` (fluxo de controle e vetores) e
  `escopos.cm` (sombreamento e blocos aninhados).
- Erros lexicos: `erros.cm`. Erros sintaticos: `syntax-error.cm`.
- Erros semanticos: `semantico.cm` (um erro de cada tipo, comentado linha a
  linha), `sem-main.cm` e `main-fora-de-ordem.cm`. O `make teste` compara os
  erros acusados com os arquivos `.esperado` de cada um.
