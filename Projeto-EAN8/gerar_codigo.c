// Programa principal de geração
#include <stdio.h>
#include "ean8.h"

int main(void) {
  char identificador[] = "99999995";

  int dv = digito_verificador(identificador);

  printf("Dígito verificador: %d\n", dv);

  return 0;
}