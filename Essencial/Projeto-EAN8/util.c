// Funções auxiliares genéricas
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include "util.h"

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

// Função para validar o nome do arquivo (verifica se termina em .pbm)
int validar_nome_arquivo(const char *nome_arquivo) {
  size_t comprimento = strlen(nome_arquivo);

  if (comprimento < 4) return 1;

  if (strcmp(nome_arquivo + comprimento - 4, ".pbm") != 0) {
    return 1;
  }

  return 0;
}

int verificar_sobrescrita(const char *nome_arquivo) {

  // 1. Tentar abrir o arquivo para leitura.
  FILE *arquivo = fopen(nome_arquivo, "r");

  // 2. Verificar se o arquivo existe.
  if (arquivo == NULL) {
    if (errno == ENOENT) {
      return 0;
    } else {
      return 2;
    }
  }

  // 3. Caso exista, fechar o arquivo.
  if (fclose(arquivo) == EOF) return 2;

  // 4. Solicitar autorização para sobrescrever.
  printf("O arquivo resultante já existe.\n");
  printf("Deseja sobrescrevê-lo? (s/n): ");
  
  // 5. Receber a resposta do usuário.
  char resposta[16];
  if (fgets(resposta, sizeof resposta, stdin) == NULL) {
    return 1;
  }

  // 6. Retornar o resultado.
  if (strcmp(resposta, "s\n") == 0 || strcmp(resposta, "S\n") == 0) {
    return 0;
  }

  return 1;
}

void informar_erro(const char *mensagem, const char *programa) {
  fprintf(stderr, "Erro: %s\n", mensagem);

  if (programa != NULL) {
    fprintf(stderr, "Consulte '%s --help' para mais informações.\n", programa);
  }
}