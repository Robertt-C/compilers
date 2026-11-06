# Makefile do compilador C-
#   make         compila
#   make teste   testa o parser e roda o scanner nos arquivos existentes
#   make clean   apaga os arquivos gerados

CC     = gcc
CFLAGS = -Wall

cminus: main.o parser.o lex.yy.o
	$(CC) $(CFLAGS) -o cminus main.o parser.o lex.yy.o

lex.yy.c: cminus.l
	flex cminus.l

lex.yy.o: lex.yy.c globals.h scan.h
	$(CC) $(CFLAGS) -c lex.yy.c

main.o: main.c globals.h scan.h parser.h
	$(CC) $(CFLAGS) -c main.c

parser.c parser.h: parser.y
	bison -d -o parser.c parser.y

parser.o: parser.c parser.h globals.h scan.h
	$(CC) $(CFLAGS) -c parser.c

teste: cminus
	./cminus testes/exp.cm
	./cminus --scan testes/mdc.cm
	./cminus --scan testes/sort.cm
	./cminus --scan testes/erros.cm

clean:
	rm -f cminus *.o lex.yy.c

.PHONY: teste clean
