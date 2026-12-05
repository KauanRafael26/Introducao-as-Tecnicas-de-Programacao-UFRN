// Protótipos das funções auxiliares
#ifndef UTIL_H
#define UTIL_H

int converter_inteiro(const char *texto, int *valor);
int validar_nome_arquivo(const char *nome_arquivo);
int verificar_sobrescrita(const char *nome_arquivo);
void informar_erro(const char *mensagem, const char *programa);

#endif