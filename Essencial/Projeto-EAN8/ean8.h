// Protótipos e constantes do módulo EAN-8
// Interface pública: permite usar as mesmas regras nos dois executáveis.
// A guarda de inclusão evita processar estas declarações repetidamente.
#ifndef EAN8_H
#define EAN8_H

// Comprimentos sem o terminador '\0'; buffers de strings precisam de +1.
#define TAM_IDENTIFICADOR 8
#define TAM_CODIGO 67

// Calcula o DV a partir dos sete primeiros caracteres numéricos.
int digito_verificador(const char *identificador);
// 0 = válido; 1 = comprimento; 2 = caractere inválido; 3 = DV incorreto.
int validar_identificador(const char *identificador);
// Codifica um identificador válido em um buffer com TAM_CODIGO + 1 bytes.
void codificar_ean8(const char *identificador, char *codigo);
// Decodifica para um buffer com TAM_IDENTIFICADOR + 1 bytes.
// Retorna 0 se válido, 1 se inválido; a saída só é garantida no sucesso.
int decodificar_ean8(const char *codigo, char *identificador);

// Fim da guarda de inclusão do módulo EAN-8.
#endif