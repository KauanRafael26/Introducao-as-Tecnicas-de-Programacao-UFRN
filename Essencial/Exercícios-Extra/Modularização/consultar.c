#include <stdio.h>

#include "identificador.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Erro: Apresente apenas um argumento de linha de comando.\n");
    return 1;
  } else {
    if (verificar(argv[1]) == 1) {
      printf("Primeiro dígito: %c\n", argv[1][0]);
      printf("Último dígito: %c\n", argv[1][7]);
    } else {
      printf("Argumento inválido\n");
      return 2;
    }
  }

  return 0;
}