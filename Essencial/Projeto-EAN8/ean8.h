// Protótipos e constantes do módulo EAN-8
#ifndef EAN8_H
#define EAN8_H

#define TAM_IDENTIFICADOR 8
#define TAM_CODIGO 67

int digito_verificador(const char *identificador);
int validar_identificador(const char *identificador);
void codificar_ean8(const char *identificador, char *codigo);
int decodificar_ean8(const char *codigo, char *identificador);

#endif