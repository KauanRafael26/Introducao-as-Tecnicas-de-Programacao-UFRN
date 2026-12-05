// Validação, codificação e decodificação EAN-8.
#include <ctype.h>
#include <string.h>
#include "ean8.h"

static const char L_CODE[10][8] = {
  "0001101", "0011001", "0010011", "0111101", "0100011",
  "0110001", "0101111", "0111011", "0110111", "0001011"
};

static const char R_CODE[10][8] = {
  "1110010", "1100110", "1101100", "1000010", "1011100",
  "1001110", "1010000", "1000100", "1001000", "1110100"
};

int digito_verificador(const char *identificador) {
  int soma = 0;

  for (int i = 0; i < TAM_IDENTIFICADOR - 1; i++) {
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

int validar_identificador(const char *identificador) {
  // 1. Validar o comprimento da string.
  if (strlen(identificador) != TAM_IDENTIFICADOR) return 1;

  // 2. Verificar se todos os caracteres são numéricos.
  for (int i = 0; i < TAM_IDENTIFICADOR; i++) {
    if (!isdigit((unsigned char) identificador[i])) return 2;
  }

  // 3. Calcular e conferir o dígito verificador.
  int dv_informado = identificador[TAM_IDENTIFICADOR - 1] - '0';
  int dv_calculado = digito_verificador(identificador);

  if (dv_informado != dv_calculado) return 3;

  // 4. Retornar 0 se o identificador for válido.
  return 0;
}

void codificar_ean8(const char *identificador, char *codigo) {
  // Inicializar a string do código
  codigo[0] = '\0';
  int indice_identificador = 0;

  // 1. Inserir o marcador inicial.
  strcat(codigo, "101");

  // 2. Codificar os quatro primeiros dígitos.
  for (; indice_identificador < TAM_IDENTIFICADOR / 2; indice_identificador++) {
    int digito = identificador[indice_identificador] - '0';
    strcat(codigo, L_CODE[digito]);
  }

  // 3. Inserir o marcador central.
  strcat(codigo, "01010");

  // 4. Codificar os quatro últimos dígitos.
  for (; indice_identificador < TAM_IDENTIFICADOR; indice_identificador++) {
    int digito = identificador[indice_identificador] - '0';
    strcat(codigo, R_CODE[digito]);
  }

  // 5. Inserir o marcador final.
  strcat(codigo, "101");
}

int decodificar_ean8(const char *codigo, char *identificador) {
  // 1. Validar o comprimento do código.
  if (strlen(codigo) != TAM_CODIGO) return 1;

  // 2. Validar os marcadores.
  if (strncmp(codigo, "101", 3) != 0 || strncmp(codigo + 31, "01010", 5) != 0 || strncmp(codigo + 64, "101", 3) != 0) {
    return 1;
  }

  // 3. Decodificar os quatro primeiros dígitos.
  for (int i = 0; i < TAM_IDENTIFICADOR / 2; i++) {
    int inicio = 3 + i * 7;
    int encontrado = -1;

    for (int d = 0; d < 10; d++) {
      if (strncmp(codigo + inicio, L_CODE[d], 7) == 0) {
        encontrado = d;
        identificador[i] = encontrado + '0';
        break;
      }
    }

    if (encontrado == -1) return 1;
  }

  // 4. Decodificar os quatro últimos dígitos.
  for (int i = 4; i < TAM_IDENTIFICADOR; i++) {
    int inicio = 36 + (i - 4) * 7;
    int encontrado = -1;

    for (int d = 0; d < 10; d++) {
      if (strncmp(codigo + inicio, R_CODE[d], 7) == 0) {
        encontrado = d;
        identificador[i] = encontrado + '0';
        break;
      }
    }

    if (encontrado == -1) return 1;
  }

  // 5. Finalizar a string do identificador.
  identificador[TAM_IDENTIFICADOR] = '\0';
  
  // 6. Validar o identificador recuperado.
  if (validar_identificador(identificador) != 0) {
    return 1;
  }
  
  // 7. Retornar o resultado.
  return 0;
}