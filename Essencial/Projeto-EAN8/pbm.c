// Criação, leitura, escrita e liberação de imagens
#include <stdlib.h>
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