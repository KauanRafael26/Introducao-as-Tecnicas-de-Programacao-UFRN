// Programa principal de geração
#include <stdio.h>
#include "ean8.h"
#include "pbm.h"

void preencher_codigo(Imagem *imagem, const char *codigo, int margem, int pixels_por_modulo, int altura_barras) {
  // 1. Percorrer as linhas ocupadas pelas barras.
  for (int i = margem; i < margem + altura_barras; i++) {
    // 2. Percorrer as colunas ocupadas pelas barras.
    for (int j = margem; j < margem + TAM_CODIGO * pixels_por_modulo; j++) {
      // 3. Identificar o módulo correspondente à coluna.
      int indice_do_modulo = (j - margem) / pixels_por_modulo;
      // 4. Preencher o pixel com o valor do módulo.
      imagem->pixels[i][j] = codigo[indice_do_modulo] - '0';
    }
  }
}

int main(int argc, char *argv[]) {
  // 1. Verificar se o identificador foi informado.
  if (argc < 2) {
    printf("Erro: Adicione um identificador.\n");
    return 1;
  }

  // 2. Validar o identificador.
  int validacao = validar_identificador(argv[1]);
  
  // 3. Informar o erro específico, caso seja inválido.
  if (validacao != 0) {
    printf("Erro: Identificador inválido.\n");
    
    if (validacao == 1) {
      printf("O identificador deve ter 8 caracteres.\n");
    } else if (validacao == 2) {
      printf("Todos os caracteres devem ser numéricos.\n");
    } else if (validacao == 3) {
      printf("O dígito verificador é inválido.\n");
    }

    return 1;
  }

  // 4. Declarar a string de codificação.
  char identificador_codificado[TAM_CODIGO + 1];

  // 5. Codificar o identificador.
  codificar_ean8(argv[1], identificador_codificado);

  // 6. Definir os parâmetros provisórios da imagem.
  int margem = 4;
  int pixels_por_modulo = 3;
  int altura_barras = 50;

  // 7. Calcular as dimensões da imagem.
  int largura = TAM_CODIGO * pixels_por_modulo + 2 * margem;
  int altura = altura_barras + 2 * margem;

  // 8. Criar a imagem.
  Imagem *imagem = criar_imagem(largura, altura);

  // 9. Verificar se a imagem foi criada.
  if (imagem == NULL) {
    printf("Erro: Falha ao criar a imagem.\n");
    return 1;
  }

  // 10. Preencher a imagem com o código de barras.
  preencher_codigo(imagem, identificador_codificado, margem, pixels_por_modulo, altura_barras);

  // 11. Salvar a imagem em um arquivo PBM.
  int salvamento = salvar_pbm(imagem, "teste_ean8.pbm");

  // 12. Liberar a imagem.
  liberar_imagem(imagem);

  // 13. Verificar o resultado da operação de salvamento.
  if (salvamento == 1) {
    printf("Erro: Falha ao salvar a imagem.\n");
    return 2;
  }

  return 0;
}