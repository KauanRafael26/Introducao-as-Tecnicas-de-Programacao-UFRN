CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

COMUNS = ean8.c pbm.c util.c
CABECALHOS = ean8.h pbm.h util.h

.PHONY: all clean

all: gerar_codigo ler_codigo

gerar_codigo: gerar_codigo.c $(COMUNS) $(CABECALHOS)
	$(CC) $(CFLAGS) gerar_codigo.c $(COMUNS) -o $@

ler_codigo: ler_codigo.c $(COMUNS) $(CABECALHOS)
	$(CC) $(CFLAGS) ler_codigo.c $(COMUNS) -o $@

clean:
	rm -f gerar_codigo ler_codigo