# COMPILAÇÃO | Dois programas independentes com módulos compartilhados.
# CC define o compilador; CFLAGS seleciona C11 e habilita avisos.
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

# Fontes e cabeçalhos utilizados pelos dois executáveis.
# Listar os cabeçalhos como dependências permite recompilar após modificações.
COMUNS = ean8.c pbm.c util.c
CABECALHOS = ean8.h pbm.h util.h

# all e clean são alvos de ação, não nomes de arquivos a serem produzidos.
.PHONY: all clean

# Alvo padrão: make compila os dois programas.
# Cada executável usa seu próprio main e as mesmas três fontes comuns.
all: gerar_codigo ler_codigo

# GERADOR: recompila se uma fonte ou cabeçalho listado estiver mais recente.
# $@ representa o nome do alvo (gerar_codigo).
gerar_codigo: gerar_codigo.c $(COMUNS) $(CABECALHOS)
	$(CC) $(CFLAGS) gerar_codigo.c $(COMUNS) -o $@

# EXTRATOR: compila separadamente, sem incluir o main do gerador.
ler_codigo: ler_codigo.c $(COMUNS) $(CABECALHOS)
	$(CC) $(CFLAGS) ler_codigo.c $(COMUNS) -o $@

# LIMPEZA: make clean remove somente os dois executáveis.
# rm -f não solicita confirmação nem falha se os executáveis não existirem.
clean:
	rm -f gerar_codigo ler_codigo