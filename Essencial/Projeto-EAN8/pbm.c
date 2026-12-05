// Criação, leitura, escrita e liberação de imagens
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "pbm.h"
#include "util.h"

#define MAX_DIMENSAO 10000
#define MAX_PIXELS 10000000

Imagem *criar_imagem(int largura, int altura) {
  // 1. Validar as dimensões.
  if (largura <= 0 || altura <= 0) return NULL;

  if (largura > MAX_DIMENSAO ||
      altura > MAX_DIMENSAO ||
      largura > MAX_PIXELS / altura) {
    return NULL;
  }

  // 2. Alocar a estrutura Imagem.
  Imagem *imagem = malloc(sizeof(Imagem));

  if (imagem == NULL) return NULL;

  // 3. Armazenar a largura e a altura.
  imagem->largura = largura;
  imagem->altura = altura;

  // 4. Alocar o array de ponteiros para as linhas.
  imagem->pixels = malloc(altura * sizeof(int *));

  if (imagem->pixels == NULL) {
    free(imagem);
    return NULL;
  }

  // 5. Alocar os pixels de cada linha.
  for (int i = 0; i < altura; i++) {
    imagem->pixels[i] = calloc(largura, sizeof(int));

    if (imagem->pixels[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(imagem->pixels[j]);
      }

      free(imagem->pixels);
      free(imagem);

      return NULL;
    }
  }

  // 6. Retornar o ponteiro para a imagem.
  return imagem;
}

void liberar_imagem(Imagem *imagem) {

  // 1. Verificar se imagem é NULL.
  if (imagem == NULL) return;

  // 2. Liberar cada linha da matriz.
  for (int i = 0; i < imagem->altura; i++) {
    free(imagem->pixels[i]);
  }

  // 3. Liberar o array de ponteiros.
  free(imagem->pixels);

  // 4. Liberar a estrutura Imagem.
  free(imagem);
}

int salvar_pbm(const Imagem *imagem, const char *nome_arquivo) {
  // 1. Abrir o arquivo para escrita.
  FILE *arquivo;
  arquivo = fopen(nome_arquivo, "w");

  // 2. Verificar se o arquivo foi aberto.
  if (arquivo == NULL) {
    return 1;
  }

  // 3. Escrever o cabeçalho PBM.
  if (fprintf(arquivo, "P1\n%d %d\n", imagem->largura, imagem->altura) < 0) {
    fclose(arquivo);
    return 1;
  }

  // 4. Escrever os pixels da matriz.
  for (int i = 0; i < imagem->altura; i++) {
    for (int j = 0; j < imagem->largura; j++) {
      if (fprintf(arquivo, "%d", imagem->pixels[i][j]) < 0) {
        fclose(arquivo);
        return 1;
      }
    }

    if (fprintf(arquivo, "\n") < 0) {
      fclose(arquivo);
      return 1;
    }
  }

  // 5. Fechar o arquivo.
  if (fclose(arquivo) == EOF) return 1;

  // 6. Retornar o resultado da operação.
  return 0;
}

static int proximo_caractere_pbm(FILE *arquivo) {
  int caractere;

  while ((caractere = fgetc(arquivo)) != EOF) {
    if (isspace(caractere)) {
      continue;
    }

    if (caractere == '#') {
      while ((caractere = fgetc(arquivo)) != '\n' && caractere != EOF) {
        // Ignorar o comentário.
      }

      continue;
    }

    return caractere;
  }

  return EOF;
}

static int ler_dimensao_pbm(FILE *arquivo, int *valor) {
  char texto[32];
  int i = 0;

  int caractere = proximo_caractere_pbm(arquivo);

  // 1. Armazenar os dígitos na string.
  while (caractere >= '0' && caractere <= '9') {
    if (i >= 31) return 1;

    texto[i++] = (char) caractere;
    caractere = fgetc(arquivo);
  }

  // 2. Verificar se a leitura foi válida.
  if (i == 0 || (!isspace(caractere) && caractere != '#')) {
    return 1;
  }

  // 3. Devolver o marcador de comentário ao arquivo.
  if (caractere == '#' && ungetc(caractere, arquivo) == EOF) {
    return 1;
  }

  // 4. Finalizar a string.
  texto[i] = '\0';

  // 5. Converter e validar a dimensão.
  if (converter_inteiro(texto, valor) != 0 || *valor <= 0) {
    return 1;
  }

  return 0;
}

Imagem *ler_pbm(const char *nome_arquivo) {
  // 1. Abrir o arquivo para leitura.
  FILE *arquivo = fopen(nome_arquivo, "r");

  // 2. Verificar se o arquivo foi aberto.
  if (arquivo == NULL) return NULL;

  // 3. Ler e validar o formato P1.
  if (fgetc(arquivo) != 'P' || fgetc(arquivo) != '1') {
    fclose(arquivo);
    return NULL;
  }

  int separador = fgetc(arquivo);
  if((!isspace(separador) && separador != '#') || ungetc(separador, arquivo) == EOF) {
    fclose(arquivo);
    return NULL;
  }

  // 4. Ler e validar a largura e a altura.
  int largura, altura;
  if (ler_dimensao_pbm(arquivo, &largura) != 0 || ler_dimensao_pbm(arquivo, &altura) != 0) {
    fclose(arquivo);
    return NULL;
  }

  // 5. Criar a imagem com criar_imagem().
  Imagem *imagem = criar_imagem(largura, altura);
  if (imagem == NULL) {
    fclose(arquivo);
    return NULL;
  }

  // 6. Ler e validar os pixels.
  for (int i = 0; i < altura; i++) {
    for (int j = 0; j < largura; j++) {
      int pixel = proximo_caractere_pbm(arquivo);

      if (pixel != '0' && pixel != '1') {
        liberar_imagem(imagem);
        fclose(arquivo);
        return NULL;
      }

      imagem->pixels[i][j] = pixel - '0';
    }
  }

  // 7. Fechar o arquivo.
  int extra = proximo_caractere_pbm(arquivo);
  int erro = ferror(arquivo);
  int fechamento = fclose(arquivo);

  if (extra != EOF || erro || fechamento == EOF) {
    liberar_imagem(imagem);
    return NULL;
  }

  // 8. Retornar o ponteiro para a imagem.
  return imagem;
}