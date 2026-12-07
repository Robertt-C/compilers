# Testes do compilador C-

Cada programa `<nome>.cm` tem ao lado o arquivo `<nome>.saida`, com tudo o
que o compilador imprime para ele: as mensagens de erro e, quando a
compilacao chega a analise semantica, a arvore sintatica e a tabela de
simbolos. Nos programas de erro, cada linha que deve ser acusada esta
marcada no codigo com um comentario `/* ERRO ... */`, e o cabecalho do
arquivo explica a regra testada.

```sh
make teste     # compila todos os programas e compara com os .saida
make saidas    # regera os .saida (depois de mudar o compilador)
./cminus testes/semanticos/01-variavel-nao-declarada.cm
```

O `make teste` exige que os programas de `validos/` compilem sem erros
(codigo de saida 0) e que os das outras pastas terminem com erro
(codigo 1), com a saida igual ao `.saida`.

## Programas validos (`validos/`)

Compilam sem erros: o compilador imprime a arvore sintatica, a tabela de simbolos e `Programa valido: nenhum erro encontrado.`

| Arquivo | O que testa |
|---|---|
| [`control-flow.cm`](validos/control-flow.cm) | if/else, while, bloco vazio e vetor local passado como argumento. |
| [`escopos.cm`](validos/escopos.cm) | Parametro que esconde uma global, variaveis de mesmo nome em blocos irmaos e chamada a main antes da sua declaracao. |
| [`lexer-parser.cm`](validos/lexer-parser.cm) | Todos os operadores aritmeticos e relacionais da linguagem. |
| [`mdc.cm`](validos/mdc.cm) | Maximo divisor comum (exemplo do apendice A.3): recursao, input e output. |
| [`sort.cm`](validos/sort.cm) | Ordenacao por selecao (exemplo do apendice A.3): vetor global, parametro vetor, while e if. |

## Erros lexicos (`lexicos/`)

Formato: `ERRO LÉXICO: <lexema> LINHA: <n>`. Com erro lexico a compilacao para depois da analise sintatica.

| Arquivo | O que testa | Mensagens do compilador |
|---|---|---|
| [`01-caractere-invalido.cm`](lexicos/01-caractere-invalido.cm) | Caractere que nao pertence a C- (`@`). | `ERRO LÉXICO: @ LINHA: 6` |
| [`02-exclamacao-sem-igual.cm`](lexicos/02-exclamacao-sem-igual.cm) | `!` sozinho; em C- so existe o operador `!=`. | `ERRO LÉXICO: ! LINHA: 6` |
| [`03-comentario-nao-fechado.cm`](lexicos/03-comentario-nao-fechado.cm) | Comentario `/*` que nunca fecha; o erro aponta a linha onde ele comeca. | `ERRO LÉXICO: /* LINHA: 8` |
| [`04-simbolos-invalidos.cm`](lexicos/04-simbolos-invalidos.cm) | Varios simbolos invalidos (`#`, `&`, `\|`, `.`, `%`), um por linha. | `ERRO LÉXICO: # LINHA: 6`<br>`ERRO LÉXICO: & LINHA: 7`<br>`ERRO LÉXICO: \| LINHA: 8`<br>`ERRO LÉXICO: . LINHA: 9`<br>`ERRO LÉXICO: % LINHA: 10` |
| [`05-varios-erros-lexicos.cm`](lexicos/05-varios-erros-lexicos.cm) | Arquivo para o modo `--scan`: erros lexicos misturados com comandos fora de funcao, que tambem geram erros sintaticos. | `ERRO SINTÁTICO: a LINHA: 3`<br>`ERRO LÉXICO: @ LINHA: 3`<br>`ERRO SINTÁTICO: a LINHA: 4`<br>`ERRO LÉXICO: $ LINHA: 4`<br>`ERRO SINTÁTICO: if LINHA: 5`<br>`ERRO LÉXICO: ! LINHA: 5`<br>`ERRO SINTÁTICO: if LINHA: 6`<br>`ERRO SINTÁTICO: a LINHA: 7`<br>`ERRO SINTÁTICO: a LINHA: 9`<br>`ERRO LÉXICO: /* LINHA: 11` |
| [`06-numero-fora-do-intervalo.cm`](lexicos/06-numero-fora-do-intervalo.cm) | `NUM` maior que o maior `int` (2147483647); o proprio 2147483647 e valido. | `ERRO LÉXICO: 4294967296 LINHA: 4`<br>`ERRO LÉXICO: 99999999999 LINHA: 10` |

## Erros sintaticos (`sintaticos/`)

Formato: `ERRO SINTÁTICO: <token> LINHA: <n>`, onde o token e aquele em que o parser percebeu o erro. Depois de um erro o parser descarta tokens ate o proximo `;` e continua; quando so consegue se recuperar no nivel global, aparecem erros em cascata (marcados na descricao).

| Arquivo | O que testa | Mensagens do compilador |
|---|---|---|
| [`01-falta-ponto-e-virgula.cm`](sintaticos/01-falta-ponto-e-virgula.cm) | Falta `;`: o erro aparece no token seguinte. | `ERRO SINTÁTICO: y LINHA: 7` |
| [`02-parenteses-desbalanceados.cm`](sintaticos/02-parenteses-desbalanceados.cm) | Falta `)` em uma expressao. | `ERRO SINTÁTICO: ; LINHA: 6` |
| [`03-falta-chave-final.cm`](sintaticos/03-falta-chave-final.cm) | Falta a `}` final: erro no fim do arquivo (EOF), na linha do ultimo token. | `ERRO SINTÁTICO: EOF LINHA: 7` |
| [`04-expressao-incompleta.cm`](sintaticos/04-expressao-incompleta.cm) | Falta o valor depois do `=`; mostra tambem que, com erro sintatico, a analise semantica nao roda. | `ERRO SINTÁTICO: ; LINHA: 9` |
| [`05-declaracao-depois-de-comando.cm`](sintaticos/05-declaracao-depois-de-comando.cm) | Declaracao local depois de um comando (em C- as declaracoes vem primeiro). | `ERRO SINTÁTICO: int LINHA: 7` |
| [`06-identificador-com-digito.cm`](sintaticos/06-identificador-com-digito.cm) | `x1` vira os tokens `x` e `1`, pois ID so tem letras. Tem erros em cascata. | `ERRO SINTÁTICO: 1 LINHA: 8`<br>`ERRO SINTÁTICO: output LINHA: 9`<br>`ERRO SINTÁTICO: } LINHA: 10` |
| [`07-expressao-fora-de-funcao.cm`](sintaticos/07-expressao-fora-de-funcao.cm) | Expressao solta no nivel global. | `ERRO SINTÁTICO: 2 LINHA: 3` |
| [`08-parametros-vazios.cm`](sintaticos/08-parametros-vazios.cm) | `f()` em vez de `f(void)`. Tem erros em cascata. | `ERRO SINTÁTICO: ) LINHA: 5`<br>`ERRO SINTÁTICO: } LINHA: 8`<br>`ERRO SINTÁTICO: } LINHA: 13` |
| [`09-prototipo-de-funcao.cm`](sintaticos/09-prototipo-de-funcao.cm) | Prototipo `int f(int n);` sem corpo (C- nao tem prototipos). | `ERRO SINTÁTICO: ; LINHA: 3` |
| [`10-relacional-encadeado.cm`](sintaticos/10-relacional-encadeado.cm) | `a < b < c`: relacionais nao se associam. | `ERRO SINTÁTICO: < LINHA: 7` |
| [`11-else-sem-if.cm`](sintaticos/11-else-sem-if.cm) | `else` sem `if`. | `ERRO SINTÁTICO: else LINHA: 7` |
| [`12-vetor-sem-tamanho.cm`](sintaticos/12-vetor-sem-tamanho.cm) | Variavel `int v[];` sem tamanho. Tem erros em cascata. | `ERRO SINTÁTICO: ] LINHA: 8`<br>`ERRO SINTÁTICO: output LINHA: 9`<br>`ERRO SINTÁTICO: } LINHA: 10` |
| [`13-if-sem-parenteses.cm`](sintaticos/13-if-sem-parenteses.cm) | Condicao do `if` sem parenteses. | `ERRO SINTÁTICO: x LINHA: 6` |

## Erros semanticos (`semanticos/`)

Formato: `ERRO SEMÂNTICO: <identificador> LINHA: <n> (<motivo>)`. A analise semantica so roda se nao houver erro lexico nem sintatico; os erros saem em ordem de linha e, depois deles, a arvore e a tabela de simbolos.

| Arquivo | O que testa | Mensagens do compilador |
|---|---|---|
| [`00-todos-os-erros.cm`](semanticos/00-todos-os-erros.cm) | Um exemplo de cada erro semantico no mesmo programa. | `ERRO SEMÂNTICO: g LINHA: 4 ('g' ja foi declarado no escopo global)`<br>`ERRO SEMÂNTICO: v LINHA: 5 (variavel 'v' declarada como void)`<br>`ERRO SEMÂNTICO: proc LINHA: 10 (funcao void 'proc' nao pode retornar valor)`<br>`ERRO SEMÂNTICO: a LINHA: 15 ('a' ja foi declarado no escopo soma)`<br>`ERRO SEMÂNTICO: soma LINHA: 16 (funcao int 'soma' deve retornar um valor)`<br>`ERRO SEMÂNTICO: semReturn LINHA: 24 (funcao int 'semReturn' nao tem comando return)`<br>`ERRO SEMÂNTICO: naoExiste LINHA: 32 (variavel 'naoExiste' nao declarada)`<br>`ERRO SEMÂNTICO: fantasma LINHA: 33 (funcao 'fantasma' nao declarada)`<br>`ERRO SEMÂNTICO: proc LINHA: 34 (funcao void 'proc' nao retorna valor para atribuicao)`<br>`ERRO SEMÂNTICO: proc LINHA: 35 (funcao void 'proc' nao retorna valor para expressao)`<br>`ERRO SEMÂNTICO: vet LINHA: 36 (atribuicao ao vetor 'vet' sem indice)`<br>`ERRO SEMÂNTICO: vet LINHA: 37 (vetor 'vet' usado sem indice em expressao)`<br>`ERRO SEMÂNTICO: x LINHA: 38 ('x' nao e um vetor)`<br>`ERRO SEMÂNTICO: soma LINHA: 39 ('soma' espera 2 argumento(s), mas recebeu 1)`<br>`ERRO SEMÂNTICO: soma LINHA: 40 ('soma' espera 2 argumento(s), mas recebeu 3)`<br>`ERRO SEMÂNTICO: usaVetor LINHA: 41 (argumento 1 de 'usaVetor' deve ser um vetor)`<br>`ERRO SEMÂNTICO: soma LINHA: 42 (argumento 1 de 'soma' deve ser int, nao vetor)`<br>`ERRO SEMÂNTICO: g LINHA: 43 ('g' nao e uma funcao)`<br>`ERRO SEMÂNTICO: soma LINHA: 44 (funcao 'soma' usada como variavel)`<br>`ERRO SEMÂNTICO: proc LINHA: 45 (funcao void 'proc' nao retorna valor para condicao do if)`<br>`ERRO SEMÂNTICO: vet LINHA: 46 (vetor 'vet' usado sem indice em condicao do while)`<br>`ERRO SEMÂNTICO: proc LINHA: 47 (funcao void 'proc' nao retorna valor para indice de vetor)` |
| [`01-variavel-nao-declarada.cm`](semanticos/01-variavel-nao-declarada.cm) | Variavel usada sem declaracao. | `ERRO SEMÂNTICO: y LINHA: 5 (variavel 'y' nao declarada)` |
| [`02-uso-antes-da-declaracao.cm`](semanticos/02-uso-antes-da-declaracao.cm) | Global usada por uma funcao antes de ser declarada. | `ERRO SEMÂNTICO: total LINHA: 6 (variavel 'total' nao declarada)` |
| [`03-variavel-fora-do-escopo.cm`](semanticos/03-variavel-fora-do-escopo.cm) | Local de bloco usada fora do bloco e local de outra funcao. | `ERRO SEMÂNTICO: dobro LINHA: 20 (variavel 'dobro' nao declarada)`<br>`ERRO SEMÂNTICO: local LINHA: 21 (variavel 'local' nao declarada)` |
| [`04-funcao-nao-declarada.cm`](semanticos/04-funcao-nao-declarada.cm) | Chamada de funcao inexistente. | `ERRO SEMÂNTICO: quadrado LINHA: 7 (funcao 'quadrado' nao declarada)` |
| [`05-redeclaracao-global.cm`](semanticos/05-redeclaracao-global.cm) | Mesmo nome duas vezes no escopo global (variavel/variavel e funcao/variavel). | `ERRO SEMÂNTICO: contador LINHA: 4 ('contador' ja foi declarado no escopo global)`<br>`ERRO SEMÂNTICO: valor LINHA: 11 ('valor' ja foi declarado no escopo global)` |
| [`06-redeclaracao-local.cm`](semanticos/06-redeclaracao-local.cm) | Parametro repetido, local repetida e local com o nome de um parametro. | `ERRO SEMÂNTICO: a LINHA: 6 ('a' ja foi declarado no escopo f)`<br>`ERRO SEMÂNTICO: b LINHA: 9 ('b' ja foi declarado no escopo f)`<br>`ERRO SEMÂNTICO: n LINHA: 16 ('n' ja foi declarado no escopo g)` |
| [`07-variavel-void.cm`](semanticos/07-variavel-void.cm) | Variavel, vetor e parametro declarados `void`. | `ERRO SEMÂNTICO: nada LINHA: 3 (variavel 'nada' declarada como void)`<br>`ERRO SEMÂNTICO: lista LINHA: 4 (variavel 'lista' declarada como void)`<br>`ERRO SEMÂNTICO: p LINHA: 6 (variavel 'p' declarada como void)` |
| [`08-tamanho-de-vetor-invalido.cm`](semanticos/08-tamanho-de-vetor-invalido.cm) | Vetor com tamanho zero, variavel ou expressao. | `ERRO SEMÂNTICO: zero LINHA: 3 (tamanho do vetor 'zero' deve ser um numero positivo)`<br>`ERRO SEMÂNTICO: v LINHA: 8 (tamanho do vetor 'v' deve ser um numero positivo)`<br>`ERRO SEMÂNTICO: w LINHA: 9 (tamanho do vetor 'w' deve ser um numero positivo)` |
| [`09-funcao-void-como-valor.cm`](semanticos/09-funcao-void-como-valor.cm) | Chamada de funcao `void` usada como valor (retorno, atribuicao, operacao, condicoes, indice, argumento). | `ERRO SEMÂNTICO: nada LINHA: 12 (funcao void 'nada' nao retorna valor para retorno)`<br>`ERRO SEMÂNTICO: nada LINHA: 19 (funcao void 'nada' nao retorna valor para atribuicao)`<br>`ERRO SEMÂNTICO: nada LINHA: 20 (funcao void 'nada' nao retorna valor para expressao)`<br>`ERRO SEMÂNTICO: nada LINHA: 21 (funcao void 'nada' nao retorna valor para condicao do if)`<br>`ERRO SEMÂNTICO: nada LINHA: 22 (funcao void 'nada' nao retorna valor para condicao do while)`<br>`ERRO SEMÂNTICO: nada LINHA: 23 (funcao void 'nada' nao retorna valor para indice de vetor)`<br>`ERRO SEMÂNTICO: output LINHA: 24 (argumento 1 de 'output' e uma funcao void)` |
| [`10-vetor-sem-indice.cm`](semanticos/10-vetor-sem-indice.cm) | Vetor sem indice fora de uma passagem de argumento. | `ERRO SEMÂNTICO: a LINHA: 7 (vetor 'a' usado sem indice em retorno)`<br>`ERRO SEMÂNTICO: v LINHA: 13 (vetor 'v' usado sem indice em atribuicao)`<br>`ERRO SEMÂNTICO: v LINHA: 14 (vetor 'v' usado sem indice em expressao)`<br>`ERRO SEMÂNTICO: v LINHA: 15 (atribuicao ao vetor 'v' sem indice)`<br>`ERRO SEMÂNTICO: v LINHA: 16 (vetor 'v' usado sem indice em condicao do if)` |
| [`11-indice-em-nao-vetor.cm`](semanticos/11-indice-em-nao-vetor.cm) | Indice em variavel simples, parametro simples e funcao. | `ERRO SEMÂNTICO: n LINHA: 4 ('n' nao e um vetor)`<br>`ERRO SEMÂNTICO: x LINHA: 11 ('x' nao e um vetor)`<br>`ERRO SEMÂNTICO: f LINHA: 12 (funcao 'f' usada como vetor)` |
| [`12-chamada-de-nao-funcao.cm`](semanticos/12-chamada-de-nao-funcao.cm) | Chamada de variavel e de vetor. | `ERRO SEMÂNTICO: x LINHA: 8 ('x' nao e uma funcao)`<br>`ERRO SEMÂNTICO: v LINHA: 9 ('v' nao e uma funcao)` |
| [`13-funcao-como-variavel.cm`](semanticos/13-funcao-como-variavel.cm) | Nome de funcao usado como valor ou como alvo de atribuicao. | `ERRO SEMÂNTICO: dobro LINHA: 11 (funcao 'dobro' usada como variavel)`<br>`ERRO SEMÂNTICO: dobro LINHA: 12 (funcao 'dobro' usada como variavel)`<br>`ERRO SEMÂNTICO: dobro LINHA: 13 (funcao 'dobro' usada como variavel)` |
| [`14-numero-de-argumentos.cm`](semanticos/14-numero-de-argumentos.cm) | Argumentos a menos ou a mais, inclusive em `input` e `output`. | `ERRO SEMÂNTICO: soma LINHA: 11 ('soma' espera 2 argumento(s), mas recebeu 1)`<br>`ERRO SEMÂNTICO: soma LINHA: 12 ('soma' espera 2 argumento(s), mas recebeu 3)`<br>`ERRO SEMÂNTICO: input LINHA: 13 ('input' espera 0 argumento(s), mas recebeu 1)`<br>`ERRO SEMÂNTICO: output LINHA: 14 ('output' espera 1 argumento(s), mas recebeu 0)` |
| [`15-tipo-de-argumento.cm`](semanticos/15-tipo-de-argumento.cm) | Int onde se espera vetor e vetor onde se espera int. | `ERRO SEMÂNTICO: primeiro LINHA: 20 (argumento 1 de 'primeiro' deve ser um vetor)`<br>`ERRO SEMÂNTICO: primeiro LINHA: 21 (argumento 1 de 'primeiro' deve ser um vetor)`<br>`ERRO SEMÂNTICO: dobro LINHA: 22 (argumento 1 de 'dobro' deve ser int, nao vetor)`<br>`ERRO SEMÂNTICO: output LINHA: 23 (argumento 1 de 'output' deve ser int, nao vetor)` |
| [`16-retorno-com-valor-em-void.cm`](semanticos/16-retorno-com-valor-em-void.cm) | `return` com valor em funcao `void`. | `ERRO SEMÂNTICO: mostra LINHA: 5 (funcao void 'mostra' nao pode retornar valor)`<br>`ERRO SEMÂNTICO: main LINHA: 11 (funcao void 'main' nao pode retornar valor)` |
| [`17-retorno-sem-valor-em-int.cm`](semanticos/17-retorno-sem-valor-em-int.cm) | `return;` sem valor em funcao `int`. | `ERRO SEMÂNTICO: quadrado LINHA: 5 (funcao int 'quadrado' deve retornar um valor)` |
| [`18-sem-main.cm`](semanticos/18-sem-main.cm) | Programa sem `void main(void)`. | `ERRO SEMÂNTICO: main LINHA: 6 (funcao main nao declarada)` |
| [`19-main-fora-de-ordem.cm`](semanticos/19-main-fora-de-ordem.cm) | `main` que nao e a ultima declaracao. | `ERRO SEMÂNTICO: main LINHA: 2 (main deve ser a ultima declaracao do programa)` |
| [`20-main-com-assinatura-errada.cm`](semanticos/20-main-com-assinatura-errada.cm) | `main` com retorno `int` e com parametro. | `ERRO SEMÂNTICO: main LINHA: 3 (main deve ser declarada como void main(void))` |
| [`21-redeclarar-input-output.cm`](semanticos/21-redeclarar-input-output.cm) | Declarar de novo as funcoes predefinidas `input` e `output`. | `ERRO SEMÂNTICO: input LINHA: 4 ('input' ja foi declarado no escopo global)`<br>`ERRO SEMÂNTICO: output LINHA: 6 ('output' ja foi declarado no escopo global)` |
| [`22-erro-sem-cascata.cm`](semanticos/22-erro-sem-cascata.cm) | Nome com erro (nao declarado, funcao usada como valor, variavel chamada como funcao) passado para um parametro vetor: so o erro do nome e acusado, sem erro de tipo em cascata. | `ERRO SEMÂNTICO: y LINHA: 13 (variavel 'y' nao declarada)`<br>`ERRO SEMÂNTICO: fantasma LINHA: 14 (funcao 'fantasma' nao declarada)`<br>`ERRO SEMÂNTICO: primeiro LINHA: 15 (funcao 'primeiro' usada como variavel)`<br>`ERRO SEMÂNTICO: x LINHA: 16 ('x' nao e uma funcao)` |
| [`23-duas-main.cm`](semanticos/23-duas-main.cm) | Duas funcoes `main`: so a segunda e acusada, como redeclaracao. | `ERRO SEMÂNTICO: main LINHA: 9 ('main' ja foi declarado no escopo global)` |
| [`24-funcao-int-sem-return.cm`](semanticos/24-funcao-int-sem-return.cm) | Funcao `int` sem nenhum `return`. Uma funcao com `return` so dentro de um `if` nao e acusada (nao ha analise de fluxo). | `ERRO SEMÂNTICO: dobro LINHA: 5 (funcao int 'dobro' nao tem comando return)` |
