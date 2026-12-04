// Programa principal de extração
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
      if (pixel != imagem->pixels[i][coluna + 1] && pixel != imagem->pixels[i][coluna + 2]) {
        modulo_valido = 0;
        break;
      }

      // Armazenar o módulo recuperado.
      codigo[k] = pixel + '0';
    }

    // 6. Validar os módulos e os marcadores.

    // 7. Retornar o resultado.

  }

  return 1;
}