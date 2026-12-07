# Makefile do compilador C-
#   make         compila
#   make teste   compila os programas de testes/ e confere as saidas
#   make saidas  regera os arquivos .saida dos testes
#   make entrega gera o .zip para o Moodle (versao do ultimo commit)
#   make clean   apaga o executavel e os .o (lex.yy.c, parser.c e parser.h
#                ficam, para que o projeto compile sem flex e bison)

CC     = gcc
CFLAGS = -Wall

OBJS   = main.o parser.o lex.yy.o symtab.o util.o analyze.o

cminus: $(OBJS)
	$(CC) $(CFLAGS) -o cminus $(OBJS)

lex.yy.c: cminus.l
	flex cminus.l

lex.yy.o: lex.yy.c globals.h scan.h parser.h
	$(CC) $(CFLAGS) -c lex.yy.c

main.o: main.c globals.h scan.h parser.h symtab.h util.h analyze.h
	$(CC) $(CFLAGS) -c main.c

parser.c parser.h: parser.y
	bison -d -o parser.c parser.y

parser.o: parser.c parser.h globals.h scan.h util.h
	$(CC) $(CFLAGS) -c parser.c

symtab.o: symtab.c symtab.h globals.h util.h
	$(CC) $(CFLAGS) -c symtab.c

util.o: util.c util.h globals.h parser.h
	$(CC) $(CFLAGS) -c util.c

analyze.o: analyze.c analyze.h globals.h symtab.h util.h
	$(CC) $(CFLAGS) -c analyze.c

# ---------------------------------------------------------------------------
# Testes (pasta testes/, documentada em testes/README.md)
#
# Ao lado de cada programa testes/<pasta>/<nome>.cm fica <nome>.saida, com
# tudo o que o compilador imprime para ele. 'make teste' compila cada
# programa e compara o resultado com o .saida. Os de testes/validos devem
# compilar sem erros (codigo de saida 0); os das demais pastas devem
# terminar com erro (codigo 1). --strip-trailing-cr ignora o fim de linha
# CRLF que o Git do Windows grava nos arquivos .saida.
# ---------------------------------------------------------------------------
VALIDOS   = $(wildcard testes/validos/*.cm)
COM_ERROS = $(wildcard testes/lexicos/*.cm testes/sintaticos/*.cm \
                       testes/semanticos/*.cm)

teste: cminus
	@falhas=0; saida=$$(mktemp); \
	for f in $(VALIDOS) $(COM_ERROS); do \
	    ./cminus $$f > $$saida 2>&1; status=$$?; \
	    case $$f in testes/validos/*) esperado=0 ;; *) esperado=1 ;; esac; \
	    if [ $$status -ne $$esperado ]; then \
	        echo "FALHOU: $$f (codigo de saida $$status)"; \
	        falhas=$$((falhas + 1)); \
	    elif ! diff --strip-trailing-cr $${f%.cm}.saida $$saida > /dev/null; then \
	        echo "FALHOU: $$f (saida diferente de $${f%.cm}.saida)"; \
	        falhas=$$((falhas + 1)); \
	    else \
	        echo "ok: $$f"; \
	    fi; \
	done; \
	rm -f $$saida; \
	echo; echo "$$falhas teste(s) com falha"; \
	[ $$falhas -eq 0 ]

# regera os arquivos .saida com o compilador atual (depois de mudar o
# compilador, confira as novas saidas antes de fazer commit)
saidas: cminus
	@for f in $(VALIDOS) $(COM_ERROS); do \
	    ./cminus $$f > $${f%.cm}.saida 2>&1; \
	    echo "gerado: $${f%.cm}.saida"; \
	done

# ---------------------------------------------------------------------------
# Arquivo para o Moodle: todos os arquivos do repositorio (fontes, Makefile,
# testes e documentacao), sem o executavel, na versao do ultimo commit.
# ---------------------------------------------------------------------------
ENTREGA = ../compilador-cminus.zip

entrega:
	rm -f $(ENTREGA)
	git archive --format=zip --prefix=compilador-cminus/ -o $(ENTREGA) \
	    HEAD -- . ':!cminus'
	@echo "gerado: $(ENTREGA)"

clean:
	rm -f cminus *.o

.PHONY: teste saidas entrega clean
