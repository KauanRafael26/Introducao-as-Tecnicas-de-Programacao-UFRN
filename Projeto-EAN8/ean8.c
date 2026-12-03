// Validação, codificação e decodificação EAN-8.
#include "ean8.h"

int digito_verificador(const char *identificador) {
  int soma = 0;

  for (int i = 0; i < 7; i++) {
    int digito = identificador[i] - '0';

    if (i % 2 == 0) {
      soma += digito * 3;
    } else {
      soma += digito;
    }
  }

  int d_verificador = (10 - soma % 10) % 10;

  return d_verificador;
}