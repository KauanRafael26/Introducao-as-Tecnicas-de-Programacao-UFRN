// Funções auxiliares genéricas
// MÓDULO UTIL | Funções genéricas, sem dependência da codificação EAN-8.
// stdlib.h: strtol; errno.h: códigos de erro; limits.h: limites de int.
// string.h: operações com strings; stdio.h: arquivos e fluxos do terminal.
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include "util.h"

/*
 * UTIL.1 — Conversão segura de uma string para inteiro decimal.
 * texto: entrada terminada em '\0'; valor: endereço para gravar o resultado.
 * Retorno: 0 = conversão bem-sucedida; 1 = texto inválido ou fora do intervalo.
 * O destino só é escrito depois de todas as verificações.
 */
int converter_inteiro(const char *texto, int *valor) {
  // 1. Converter a string com strtol().
  // fim apontará para o primeiro caractere não convertido por strtol.
  char *fim;
  // Reiniciar errno evita confundir uma falha anterior com a conversão atual.
  errno = 0;

  // Base 10; long permite conferir o intervalo antes de converter para int.
  long numero = strtol(texto, &fim, 10);

  // 2. Verificar se a conversão foi válida.
  // Nenhum caractere foi convertido: por exemplo, string vazia ou letras.
  if (fim == texto) return 1;
  // Rejeitar conteúdo restante, como parte decimal ou letras após o número.
  if (*fim != '\0') return 1;
  // ERANGE indica valor fora do intervalo representável por long.
  if (errno == ERANGE) return 1;

  // 3. Verificar os limites do tipo int.
  // Mesmo um long válido pode não caber em int; verificar antes do cast.
  if (numero < INT_MIN || numero > INT_MAX) return 1;

  // 4. Armazenar o resultado em *valor.
  // O ponteiro permite devolver o inteiro ao chamador sem confundi-lo com o status.
  *valor = (int) numero;

  // 5. Retornar 0 em caso de sucesso.
  return 0;
}

// Função para validar o nome do arquivo (verifica se termina em .pbm)
/*
 * UTIL.2 — Verificação da extensão de saída.
 * Retorna 0 se a string termina exatamente em ".pbm", ou 1 caso contrário.
 * Não verifica existência, permissões ou conteúdo do arquivo.
 */
int validar_nome_arquivo(const char *nome_arquivo) {
  size_t comprimento = strlen(nome_arquivo);

  // Quatro caracteres são necessários para o sufixo, incluindo o ponto.
  if (comprimento < 4) return 1;

  // Avançar até os quatro últimos caracteres; strcmp é sensível a maiúsculas.
  if (strcmp(nome_arquivo + comprimento - 4, ".pbm") != 0) {
    return 1;
  }

  return 0;
}

/*
 * UTIL.3 — Confirmação de sobrescrita.
 * Retorno: 0 = destino não encontrado (ENOENT) ou autorização recebida;
 *          1 = autorização não recebida; 2 = outra falha de acesso/fechamento.
 * Apenas consulta o arquivo: não escreve, não remove e não trunca seu conteúdo.
 */
int verificar_sobrescrita(const char *nome_arquivo) {

  // 1. Tentar abrir o arquivo para leitura.
  // A abertura em modo de leitura evita apagar conteúdo antes da autorização.
  FILE *arquivo = fopen(nome_arquivo, "r");

  // 2. Verificar se o arquivo existe.
  if (arquivo == NULL) {
    // ENOENT significa que o caminho não foi encontrado; a escrita posterior
    // ainda poderá falhar se, por exemplo, a pasta de destino não existir.
    if (errno == ENOENT) {
      return 0;
    } else {
      // Outra falha de abertura não é tratada como ausência do arquivo.
      return 2;
    }
  }

  // 3. Caso exista, fechar o arquivo.
  // Fechar o descritor antes de aguardar a resposta interativa.
  if (fclose(arquivo) == EOF) return 2;

  // 4. Solicitar autorização para sobrescrever.
  printf("O arquivo resultante já existe.\n");
  printf("Deseja sobrescrevê-lo? (s/n): ");
  
  // 5. Receber a resposta do usuário.
  // fgets limita a quantidade lida ao tamanho do vetor menos o terminador.
  char resposta[16];
  // Fim da entrada ou falha de leitura não concedem autorização.
  if (fgets(resposta, sizeof resposta, stdin) == NULL) {
    return 1;
  }

  // 6. Retornar o resultado.
  // Somente as respostas exatas s ou S seguidas de quebra de linha são aceitas.
  if (strcmp(resposta, "s\n") == 0 || strcmp(resposta, "S\n") == 0) {
    return 0;
  }

  // Qualquer outra resposta preserva o arquivo existente.
  return 1;
}

/*
 * UTIL.4 — Padronização das mensagens de erro.
 * mensagem: texto da falha, sem o prefixo "Erro:".
 * programa: nome/caminho do executável, ou NULL para omitir a sugestão de ajuda.
 * Não encerra o programa; o chamador decide o código de retorno.
 */
void informar_erro(const char *mensagem, const char *programa) {
  // stderr mantém as falhas separadas da saída normal (stdout).
  fprintf(stderr, "Erro: %s\n", mensagem);

  // Erros de argumentos recebem orientação de uso; falhas operacionais podem
  // dispensá-la, passando NULL como segundo argumento.
  if (programa != NULL) {
    fprintf(stderr, "Consulte '%s --help' para mais informações.\n", programa);
  }
}