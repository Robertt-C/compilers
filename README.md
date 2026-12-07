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
     atribuicoes, operacoes, chamadas, indices, condicoes e retornos. Um
     nome que ja gerou erro (nao declarado, por exemplo) recebe um tipo de
     erro, aceito em qualquer contexto, para nao gerar erros em cascata.
4. O compilador imprime os `ERRO SEMÂNTICO` em ordem de linha, a arvore
   sintatica e a tabela de simbolos (nome, categoria, tipo, escopo e linhas).

As funcoes `input()` e `output()` sao predefinidas no escopo global, e `main`
pode ser chamada antes de sua declaracao, como pede o enunciado ("com excecao
das funcoes main(), input() e output()"). A ultima declaracao do programa
deve ser `void main(void)`.

Limitacoes conhecidas:

- uma chamada a `main` feita antes da declaracao de `main` e aceita, mas a
  linha dessa chamada nao aparece na coluna "Linhas" da tabela de simbolos,
  porque `main` ainda nao tem entrada na tabela nesse ponto;
- uma funcao `int` precisa ter ao menos um `return`, mas nao se verifica se
  todos os caminhos do corpo chegam a um `return` (isso exigiria analise de
  fluxo de controle; o gcc tambem so avisa, com `-Wreturn-type`).

## Uso

Requer `gcc` e `make`. O `flex` e o `bison` so sao necessarios se `cminus.l`
ou `parser.y` forem alterados, pois `lex.yy.c`, `parser.c` e `parser.h` ja
estao no repositorio (`make clean` apaga so o executavel e os `.o`).

```sh
make                                  # compila o executavel cminus
./cminus testes/validos/mdc.cm        # compila um programa C-
make teste                            # roda todos os testes
```

Ao compilar um programa, o `cminus` imprime:

- sem erros: a arvore sintatica, a tabela de simbolos e
  `Programa valido: nenhum erro encontrado.`;
- com erros semanticos: os `ERRO SEMÂNTICO`, a arvore, a tabela e a
  quantidade de erros;
- com erros lexicos ou sintaticos: os `ERRO LÉXICO` / `ERRO SINTÁTICO` e o
  aviso de que a compilacao foi interrompida.

O codigo de saida e 0 quando nao ha erros e 1 quando ha.

O modo `--scan` mostra os tokens reconhecidos pelo analisador lexico (codigo
de saida 1 se houver erro lexico):

```sh
./cminus --scan testes/validos/mdc.cm
```

## Testes

A pasta `testes/` tem um programa para cada tipo de erro que o compilador
acusa (lexico, sintatico e semantico) e programas validos. Cada programa vem
com o arquivo `.saida`, que guarda tudo o que o compilador imprime para ele.
O mapa completo, com as mensagens de cada teste, esta em
[`testes/README.md`](testes/README.md).

## Entrega

```sh
make entrega
```

Gera `../compilador-cminus.zip` com todos os arquivos do repositorio
(fontes, Makefile, testes e documentacao), sem o executavel, na versao do
ultimo commit.
