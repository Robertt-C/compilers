# Makefile do compilador C-
#   make         compila
#   make teste   testa o parser e roda o scanner nos arquivos existentes
#   make clean   apaga os arquivos gerados

CC     = gcc
CFLAGS = -Wall

OBJS   = main.o parser.o lex.yy.o symtab.o util.o

cminus: $(OBJS)
	$(CC) $(CFLAGS) -o cminus $(OBJS)

lex.yy.c: cminus.l
	flex cminus.l

lex.yy.o: lex.yy.c globals.h scan.h parser.h
	$(CC) $(CFLAGS) -c lex.yy.c

main.o: main.c globals.h scan.h parser.h symtab.h util.h
	$(CC) $(CFLAGS) -c main.c

parser.c parser.h: parser.y
	bison -d -o parser.c parser.y

parser.o: parser.c parser.h globals.h scan.h symtab.h util.h
	$(CC) $(CFLAGS) -c parser.c

symtab.o: symtab.c symtab.h
	$(CC) $(CFLAGS) -c symtab.c

util.o: util.c util.h globals.h parser.h
	$(CC) $(CFLAGS) -c util.c

teste: cminus
	./cminus testes/mdc.cm
	./cminus testes/sort.cm
	./cminus testes/lexer-parser.cm
	./cminus testes/control-flow.cm
	@! ./cminus testes/syntax-error.cm >/dev/null 2>&1
	./cminus --scan testes/mdc.cm
	./cminus --scan testes/sort.cm
	./cminus --scan testes/lexer-parser.cm
	./cminus --scan testes/erros.cm

clean:
	rm -f cminus *.o lex.yy.c

.PHONY: teste clean
