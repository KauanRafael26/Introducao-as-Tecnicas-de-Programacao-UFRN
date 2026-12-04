// Programa principal de extração
#include <string.h>
#include "ean8.h"
#include "pbm.h"
#include "util.h"

int extrair_codigo(const Imagem *imagem, char *codigo) {
  // 1. Percorrer as linhas da imagem.
  for (int i = 0; i < imagem->altura; i++) {
    int inicio = -1;
    int fim = -1;

    // 2. Localizar o primeiro e o último pixel preto.
    for (int j = 0; j < imagem->largura; j++) {
      if (imagem->pixels[i][j] == 1) {
        if (inicio == -1) inicio = j;
        fim = j;
      }
    }

    if (inicio == -1) continue;

    // 3. Calcular a largura do código de barras.
    int largura_codigo = fim - inicio + 1;

    // 4. Determinar a quantidade de pixels por módulo.
    if (largura_codigo % TAM_CODIGO != 0) continue;
    int pixels_por_modulo = largura_codigo / TAM_CODIGO;

    // 5. Recuperar os 67 módulos.
    int modulo_valido = 1;

    for (int k = 0; k < TAM_CODIGO; k++) {
      int coluna = inicio + k * pixels_por_modulo;
      int pixel = imagem->pixels[i][coluna];
      
      // Verificar os demais pixels do módulo.
      for (int p = 1; p < pixels_por_modulo; p++) {
        if (pixel != imagem->pixels[i][coluna + p]) {
          modulo_valido = 0;
          break;
        }
      }
      if (!modulo_valido) break;

      // Armazenar o módulo recuperado.
      codigo[k] = pixel + '0';
    }

    if (!modulo_valido) continue;
    codigo[TAM_CODIGO] = '\0';

    // 6. Validar os módulos e os marcadores.
    if (strncmp(codigo, "101", 3) != 0 || strncmp(codigo + 31, "01010", 5) != 0 || strncmp(codigo + 64, "101", 3) != 0) {
      continue;
    }

    // 7. Retornar o resultado.
    return 0;
  }

  return 1;
}