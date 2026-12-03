// Programa principal de geração
#include <stdio.h>
#include "ean8.h"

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

  // 6. Imprimir a sequência de 67 módulos.
  printf("%s\n", identificador_codificado);

  return 0;
}