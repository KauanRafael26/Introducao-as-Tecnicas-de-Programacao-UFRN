// Criação, leitura, escrita e liberação de imagens
#include <stdlib.h>
#include <stdio.h>
#include "pbm.h"

Imagem *criar_imagem(int largura, int altura) {
  // 1. Validar as dimensões.
  if (largura <= 0 || altura <= 0) return NULL;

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