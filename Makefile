# Makefile do compilador C-
#   make         compila
#   make teste   roda o scanner nos tres arquivos de teste
#   make clean   apaga os arquivos gerados

CC     = gcc
CFLAGS = -Wall

cminus: main.o lex.yy.o
	$(CC) $(CFLAGS) -o cminus main.o lex.yy.o

lex.yy.c: cminus.l
	flex cminus.l

lex.yy.o: lex.yy.c globals.h scan.h
	$(CC) $(CFLAGS) -c lex.yy.c

main.o: main.c globals.h scan.h
	$(CC) $(CFLAGS) -c main.c

teste: cminus
	./cminus testes/mdc.cm
	./cminus testes/sort.cm
	./cminus testes/erros.cm

clean:
	rm -f cminus *.o lex.yy.c

.PHONY: teste clean
