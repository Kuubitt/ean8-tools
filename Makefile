# Makefile
#
# Compila os dois programas do projeto, "gerar" e "extrair", que compartilham
# a biblioteca ean8.c. Cada programa é compilado separadamente.
# 
# Uso:
#   make          compila gerar e extrair
#   make gerar    compila apenas o gerar
#   make extrair  compila apenas o extrair
#   make clean    apaga os arquivos gerados pela compilação

# Compilador e opções: todos os avisos ativados, padrão C11
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Alvo padrão: gera os dois executáveis
all: gerar extrair

# Biblioteca compartilhada, compilada uma única vez em ean8.o
# (-c compila sem ligar, gerando só o arquivo objeto)
ean8.o: ean8.c ean8.h
	$(CC) $(CFLAGS) -c ean8.c -o ean8.o

# Programa que gera a imagem PBM: gerar.c + biblioteca
gerar: gerar.c ean8.o ean8.h
	$(CC) $(CFLAGS) gerar.c ean8.o -o gerar

# Programa que extrai o identificador: extrair.c + biblioteca
extrair: extrair.c ean8.o ean8.h
	$(CC) $(CFLAGS) extrair.c ean8.o -o extrair

# Remove os arquivos objeto e os executáveis
clean:
	rm -f *.o gerar extrair

# all e clean não são arquivos: são sempre executados quando pedidos
.PHONY: all clean
