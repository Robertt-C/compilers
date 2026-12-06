# Makefile do compilador C-
#   make         compila
#   make teste   roda os programas de teste e confere os erros semanticos
#   make clean   apaga os arquivos gerados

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

# programas com erros semanticos: a saida deve conter exatamente as linhas
# de erro de testes/<nome>.esperado (--strip-trailing-cr ignora o fim de
# linha CRLF que o Git do Windows grava nesses arquivos)
ERROS_SEMANTICOS = semantico sem-main main-fora-de-ordem

teste: cminus
	./cminus testes/mdc.cm
	./cminus testes/sort.cm
	./cminus testes/lexer-parser.cm
	./cminus testes/control-flow.cm
	./cminus testes/escopos.cm
	@! ./cminus testes/syntax-error.cm >/dev/null 2>&1
	@for t in $(ERROS_SEMANTICOS); do \
	    ./cminus testes/$$t.cm | grep '^ERRO' \
	        | diff --strip-trailing-cr testes/$$t.esperado - || exit 1; \
	    echo "ok: erros semanticos de testes/$$t.cm"; \
	done
	./cminus --scan testes/mdc.cm
	./cminus --scan testes/sort.cm
	./cminus --scan testes/lexer-parser.cm
	./cminus --scan testes/erros.cm

clean:
	rm -f cminus *.o lex.yy.c

.PHONY: teste clean
