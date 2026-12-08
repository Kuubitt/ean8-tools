CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: gerar extrair

ean8.o: ean8.c ean8.h
	$(CC) $(CFLAGS) -c ean8.c -o ean8.o

gerar: gerar.c ean8.o ean8.h
	$(CC) $(CFLAGS) gerar.c ean8.o -o gerar

extrair: extrair.c ean8.o ean8.h
	$(CC) $(CFLAGS) extrair.c ean8.o -o extrair

clean:
	rm -f *.o gerar extrair

.PHONY: all clean
