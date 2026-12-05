// Programa principal de geração
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "ean8.h"
#include "pbm.h"
#include "util.h"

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

// Função de comando "--help" para ajudar o usuário
static void exibir_ajuda(const char *programa) {
  printf("GERADOR DE CÓDIGOS DE BARRAS EAN-8\n\n");

  printf("Gera uma imagem PBM (P1) a partir de um "
         "identificador EAN-8 válido.\n\n");

  printf("USO:\n");
  printf("  %s <identificador> [margem] "
         "[pixels_por_modulo] [altura] [arquivo]\n\n",
         programa);

  printf("ARGUMENTOS:\n");

  printf("  identificador\n");
  printf("    Identificador EAN-8 de 8 dígitos, "
         "incluindo o dígito verificador.\n\n");

  printf("  margem\n");
  printf("    Margem da imagem em pixels (>= 0).\n");
  printf("    Padrão: 4.\n\n");

  printf("  pixels_por_modulo\n");
  printf("    Largura de cada módulo em pixels (> 0).\n");
  printf("    Padrão: 3.\n\n");

  printf("  altura\n");
  printf("    Altura das barras em pixels (> 0).\n");
  printf("    Padrão: 50.\n\n");

  printf("  arquivo\n");
  printf("    Nome do arquivo PBM de saída.\n");
  printf("    Padrão: codigo.pbm.\n\n");

  printf("OPÇÕES:\n");
  printf("  --help    Exibe esta mensagem de ajuda.\n\n");

  printf("EXEMPLOS:\n");
  printf("  %s 40170725\n", programa);
  printf("  %s 40170725 4 3 50 teste.pbm\n\n", programa);

  printf("OBSERVAÇÕES:\n");
  printf("  Os argumentos opcionais são posicionais.\n");
  printf("  Caso o arquivo já exista, será solicitada "
         "autorização para sobrescrevê-lo.\n");
}

int main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "--help") == 0) {
    exibir_ajuda(argv[0]);
    return 0;
  }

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

  // 6. Definir os valores padrão.
  int margem = 4;
  int pixels_por_modulo = 3;
  int altura_barras = 50;
  const char *nome_arquivo = "codigo.pbm";

  // 7. Receber os argumentos opcionais
  // Receber a margem.
  if (argc >= 3) {
    if (converter_inteiro(argv[2], &margem) != 0 || margem < 0) {
      printf("Erro: Margem inválida.\n");
      return 1;
    }
  }
  // Receber os pixels por módulo.
  if (argc >= 4) {
    if (converter_inteiro(argv[3], &pixels_por_modulo) != 0 || pixels_por_modulo <= 0) {
      printf("Erro: Quantidade de pixels por módulo inválida.\n");
      return 1;
    }
  }
  // Receber a altura das barras.
  if (argc >= 5) {
    if (converter_inteiro(argv[4], &altura_barras) != 0 || altura_barras <= 0) {
      printf("Erro: Altura das barras inválida.\n");
      return 1;
    }
  }
  // Receber o nome do arquivo.
  if (argc >= 6) {
    nome_arquivo = argv[5];

    if (validar_nome_arquivo(nome_arquivo) != 0) {
      printf("Erro: O arquivo deve possuir a extensão '.pbm'.\n");
      return 1;
    }
  }
  // Erro de excesso de argumentos.
  if (argc > 6) {
    printf("Erro: Excesso de argumentos informados.\n");
    return 1;
  }

  // 8. Valida se as dimensões da imagem não estouram o limite de inteiros
  if (margem > INT_MAX / 2 || pixels_por_modulo > (INT_MAX - 2 * margem) / TAM_CODIGO || altura_barras > INT_MAX - 2 * margem) {
    printf("Erro: Dimensões da imagem muito grandes.\n");
    return 1;
  }

  // 9. Calcular as dimensões da imagem.
  int largura = TAM_CODIGO * pixels_por_modulo + 2 * margem;
  int altura = altura_barras + 2 * margem;

  // 10. Verificar sobrescrita.
  int sobrescrita = verificar_sobrescrita(nome_arquivo);

  if (sobrescrita == 1) {
    printf("Erro: O arquivo resultante já existe.\n");
    return 1;
  }

  if (sobrescrita == 2) {
    printf("Erro: Falha ao verificar o arquivo.\n");
    return 1;
  }

  // 11. Criar a imagem.
  Imagem *imagem = criar_imagem(largura, altura);

  // 12. Verificar se a imagem foi criada.
  if (imagem == NULL) {
    printf("Erro: Falha ao criar a imagem.\n");
    return 1;
  }

  // 13. Preencher a imagem com o código de barras.
  preencher_codigo(imagem, identificador_codificado, margem, pixels_por_modulo, altura_barras);

  // 14. Salvar a imagem em um arquivo PBM.
  int salvamento = salvar_pbm(imagem, nome_arquivo);

  // 15. Liberar a imagem.
  liberar_imagem(imagem);

  // 16. Verificar o resultado da operação de salvamento.
  if (salvamento == 1) {
    printf("Erro: Falha ao salvar a imagem.\n");
    return 1;
  }

  return 0;
}