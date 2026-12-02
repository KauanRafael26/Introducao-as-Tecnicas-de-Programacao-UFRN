#include <stdio.h>

#include "identificador.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Erro: Apresente apenas um argumento de linha de comando.\n");
    return 1;
  }
    
  if (verificar(argv[1]) == 1) {
    printf("Tamanho válido!\n");
  } else {
    printf("Tamanho inválido!\n");
    return 2;
  }
  
  return 0;
}