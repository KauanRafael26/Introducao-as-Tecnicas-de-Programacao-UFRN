// Protótipos das funções auxiliares
// Interface das funções de uso comum (argumentos, arquivos e mensagens).
// Guarda de inclusão: evita declarações repetidas ao incluir o cabeçalho.
#ifndef UTIL_H
#define UTIL_H

// Converte texto em int; 0 = sucesso, 1 = falha. Grava em *valor no sucesso.
int converter_inteiro(const char *texto, int *valor);
// Verifica apenas o sufixo .pbm (minúsculo); 0 = aceito, 1 = rejeitado.
int validar_nome_arquivo(const char *nome_arquivo);
// 0 = pode prosseguir; 1 = sobrescrita não autorizada; 2 = falha na verificação.
int verificar_sobrescrita(const char *nome_arquivo);
// Envia mensagem a stderr; se programa não for NULL, também sugere --help.
void informar_erro(const char *mensagem, const char *programa);

// Fim da guarda de inclusão do módulo auxiliar.
#endif