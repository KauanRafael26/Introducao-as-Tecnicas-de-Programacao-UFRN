// Programa principal de extração
#include <stdio.h>
#include <string.h>
#include "ean8.h"
#include "pbm.h"
#include "util.h"

int extrair_codigo(const Imagem *imagem, char *identificador) {
  char codigo[TAM_CODIGO + 1];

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

    // 6. Decodificar e validar o identificador.
    if (decodificar_ean8(codigo, identificador) != 0) continue;

    // 7. Retornar o resultado.
    return 0;
  }

  return 1;
}

static void exibir_ajuda(const char *programa) {
  printf("EXTRATOR DE CÓDIGOS DE BARRAS EAN-8\n\n");

  printf("Localiza e decodifica um código EAN-8 "
         "presente em uma imagem PBM (P1).\n\n");

  printf("USO:\n");
  printf("  %s <arquivo>\n\n", programa);

  printf("ARGUMENTOS:\n");
  printf("  arquivo\n");
  printf("    Caminho da imagem PBM a ser analisada.\n\n");

  printf("OPÇÕES:\n");
  printf("  --help    Exibe esta mensagem de ajuda.\n\n");

  printf("EXEMPLOS:\n");
  printf("  %s codigo.pbm\n", programa);
  printf("  %s exemplos/teste.pbm\n\n", programa);

  printf("SAÍDA:\n");
  printf("  Identificador EAN-8 de 8 dígitos, "
         "incluindo o dígito verificador.\n\n");

  printf("CÓDIGOS DE RETORNO:\n");
  printf("  0    Execução bem-sucedida.\n");
  printf("  1    Argumentos ou arquivo inválidos.\n");
  printf("  2    Nenhum EAN-8 válido encontrado.\n");

  printf("\nOBSERVAÇÕES:\n");
  printf("  O código deve estar orientado horizontalmente,\n");
  printf("  com barras verticais e módulos uniformes.\n");
  printf("  Apenas imagens PBM no formato P1 são suportadas.\n");
}

int main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "--help") == 0) {
    exibir_ajuda(argv[0]);
    return 0;
  }

  // 1. Verificar a quantidade de argumentos.
  if (argc != 2) {
    if (argc < 2) {
      informar_erro("Arquivo de entrada não informado.\n"
                    "Forneça o caminho de uma imagem PBM.",
                    argv[0]);
    } else {
      informar_erro("Quantidade excessiva de argumentos.\n"
                    "Informe apenas um arquivo PBM.",
                    argv[0]);
    }

    return 1;
  }

  // 2. Ler o arquivo PBM.
  Imagem *imagem = ler_pbm(argv[1]);

  // 3. Verificar se a imagem foi carregada.
  if (imagem == NULL) {
    fprintf(stderr, "Arquivo: %s\n", argv[1]);

    informar_erro("Não foi possível carregar a imagem PBM.\n"
                  "Verifique se o arquivo existe, é acessível, "
                  "está no formato P1 válido e respeita os limites "
                  "de dimensões. Verifique também a memória disponível.",
                  NULL);

    return 1;
  }

  // 4. Declarar a string do identificador.
  char identificador[TAM_IDENTIFICADOR + 1];

  // 5. Extrair o identificador.
  int extracao = extrair_codigo(imagem, identificador);

  // 6. Liberar a imagem.
  liberar_imagem(imagem);

  // 7. Verificar o resultado da extração.
  if (extracao != 0) {
    informar_erro("Nenhum código EAN-8 válido encontrado na imagem.\n"
                  "Verifique a orientação do código, a uniformidade "
                  "dos módulos e a validade do identificador.",
                  NULL);

    return 2;
  }

  // 8. Exibir o identificador.
  printf("%s\n", identificador);

  return 0;
}