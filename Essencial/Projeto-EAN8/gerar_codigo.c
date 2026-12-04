// Programa principal de geração
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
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

int converter_inteiro(const char *texto, int *valor) {
  // 1. Converter a string com strtol().
  char *fim;
  errno = 0;

  long numero = strtol(texto, &fim, 10);

  // 2. Verificar se a conversão foi válida.
  if (fim == texto) return 1;
  if (*fim != '\0') return 1;
  if (errno == ERANGE) return 1;

  // 3. Verificar os limites do tipo int.
  if (numero < INT_MIN || numero > INT_MAX) return 1;

  // 4. Armazenar o resultado em *valor.
  *valor = (int) numero;

  // 5. Retornar 0 em caso de sucesso.
  return 0;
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
  if (argc >= 6) nome_arquivo = argv[5];
  // Erro de excesso de argumentos.
  if (argc > 6) {
    printf("Erro: Excesso de argumentos informados.\n");
    return 1;
  }

  // 8. Calcular as dimensões da imagem.
  int largura = TAM_CODIGO * pixels_por_modulo + 2 * margem;
  int altura = altura_barras + 2 * margem;

  // 9. Criar a imagem.
  Imagem *imagem = criar_imagem(largura, altura);

  // 10. Verificar se a imagem foi criada.
  if (imagem == NULL) {
    printf("Erro: Falha ao criar a imagem.\n");
    return 1;
  }

  // 11. Preencher a imagem com o código de barras.
  preencher_codigo(imagem, identificador_codificado, margem, pixels_por_modulo, altura_barras);

  // 12. Salvar a imagem em um arquivo PBM.
  int salvamento = salvar_pbm(imagem, nome_arquivo);

  // 13. Liberar a imagem.
  liberar_imagem(imagem);

  // 14. Verificar o resultado da operação de salvamento.
  if (salvamento == 1) {
    printf("Erro: Falha ao salvar a imagem.\n");
    return 1;
  }

  return 0;
}