// Validação, codificação e decodificação EAN-8.
// MÓDULO EAN-8 | Regras do padrão, independentes do formato de imagem.
// ctype.h: classificação de caracteres; string.h: operações com strings.
// ean8.h: constantes e protótipos compartilhados pelos dois programas.
#include <ctype.h>
#include <string.h>
#include "ean8.h"

// Tabela da metade esquerda: o índice (0 a 9) representa o dígito.
// Cada entrada possui sete módulos e o terminador '\0'.
// static limita o acesso ao arquivo; const impede alterações na tabela.
static const char L_CODE[10][8] = {
  "0001101", "0011001", "0010011", "0111101", "0100011",
  "0110001", "0101111", "0111011", "0110111", "0001011"
};

// Tabela da metade direita: cada dígito usa o padrão complementar ao L_CODE.
// As duas tabelas são reutilizadas na codificação e na decodificação.
static const char R_CODE[10][8] = {
  "1110010", "1100110", "1101100", "1000010", "1011100",
  "1001110", "1010000", "1000100", "1001000", "1110100"
};

/*
 * EAN-8.1 — Cálculo do dígito verificador (DV).
 * Entrada: string com pelo menos os sete primeiros dígitos numéricos.
 * Retorno: inteiro de 0 a 9 correspondente ao DV calculado.
 * Não valida a entrada; validar_identificador() faz essa conferência.
 */
int digito_verificador(const char *identificador) {
  int soma = 0;

  // O oitavo dígito não participa da soma: ele será comparado ao resultado.
  for (int i = 0; i < TAM_IDENTIFICADOR - 1; i++) {
    // Subtrair '0' converte o caractere numérico em seu valor inteiro.
    int digito = identificador[i] - '0';

    // Índices pares (0, 2, 4, 6) correspondem às posições ímpares do EAN-8.
    // Pesos alternados: 3, 1, 3, 1, 3, 1, 3.
    if (i % 2 == 0) {
      soma += digito * 3;
    } else {
      soma += digito;
    }
  }

  // Complemento até o próximo múltiplo de 10.
  // O segundo % 10 garante DV igual a zero quando a soma já é múltipla de 10.
  int d_verificador = (10 - soma % 10) % 10;

  return d_verificador;
}

/*
 * EAN-8.2 — Validação de um identificador completo.
 * Entrada: string terminada em '\0', preservando eventuais zeros à esquerda.
 * Retorno: 0 = válido; 1 = comprimento; 2 = caractere; 3 = DV incorreto.
 * A ordem das verificações evita calcular o DV sobre uma entrada malformada.
 */
int validar_identificador(const char *identificador) {
  // 1. Validar o comprimento da string.
  // strlen não conta o terminador; são exigidos exatamente oito caracteres.
  if (strlen(identificador) != TAM_IDENTIFICADOR) return 1;

  // 2. Verificar se todos os caracteres são numéricos.
  for (int i = 0; i < TAM_IDENTIFICADOR; i++) {
    // O cast para unsigned char mantém o argumento de isdigit em domínio válido.
    if (!isdigit((unsigned char) identificador[i])) return 2;
  }

  // 3. Calcular e conferir o dígito verificador.
  // O último caractere é o DV informado; os sete anteriores determinam o DV esperado.
  int dv_informado = identificador[TAM_IDENTIFICADOR - 1] - '0';
  int dv_calculado = digito_verificador(identificador);

  if (dv_informado != dv_calculado) return 3;

  // 4. Retornar 0 se o identificador for válido.
  return 0;
}

/*
 * EAN-8.3 — Codificação de identificador em sequência de módulos.
 * Entrada: identificador já validado; codigo aponta para um buffer de 68 bytes.
 * Saída: string com 67 caracteres ('0' branco, '1' preto) e '\0'.
 * Estrutura: 101 | 4 x 7 L | 01010 | 4 x 7 R | 101.
 * Esta função não cria a imagem: apenas produz a representação lógica das barras.
 */
void codificar_ean8(const char *identificador, char *codigo) {
  // Inicializar a string do código
  // strcat precisa de uma string de destino válida, inicialmente vazia.
  codigo[0] = '\0';
  int indice_identificador = 0;

  // 1. Inserir o marcador inicial.
  strcat(codigo, "101");

  // 2. Codificar os quatro primeiros dígitos.
  for (; indice_identificador < TAM_IDENTIFICADOR / 2; indice_identificador++) {
    // O valor do dígito seleciona a entrada de sete módulos na tabela esquerda.
    int digito = identificador[indice_identificador] - '0';
    strcat(codigo, L_CODE[digito]);
  }

  // 3. Inserir o marcador central.
  // O separador central ocupa os índices 31 a 35 e divide os dois grupos.
  strcat(codigo, "01010");

  // 4. Codificar os quatro últimos dígitos.
  for (; indice_identificador < TAM_IDENTIFICADOR; indice_identificador++) {
    // O índice continua em 4; agora a consulta usa a tabela direita.
    int digito = identificador[indice_identificador] - '0';
    strcat(codigo, R_CODE[digito]);
  }

  // 5. Inserir o marcador final.
  // Os três módulos finais completam os 67; strcat mantém o terminador.
  strcat(codigo, "101");
}

/*
 * EAN-8.4 — Decodificação dos módulos em um identificador.
 * Entrada: codigo terminado em '\0'; identificador tem espaço para nove bytes.
 * Retorno: 0 = decodificação e validação bem-sucedidas; 1 = código inválido.
 * Em caso de erro, o conteúdo do buffer de saída não deve ser utilizado.
 */
int decodificar_ean8(const char *codigo, char *identificador) {
  // 1. Validar o comprimento do código.
  // Conferir o tamanho antes de acessar posições fixas dentro da string.
  if (strlen(codigo) != TAM_CODIGO) return 1;

  // 2. Validar os marcadores.
  // strncmp compara apenas a quantidade de caracteres indicada.
  // Os marcadores devem estar nos índices 0, 31 e 64, respectivamente.
  if (strncmp(codigo, "101", 3) != 0 || strncmp(codigo + 31, "01010", 5) != 0 || strncmp(codigo + 64, "101", 3) != 0) {
    return 1;
  }

  // 3. Decodificar os quatro primeiros dígitos.
  for (int i = 0; i < TAM_IDENTIFICADOR / 2; i++) {
    // O primeiro dígito começa após os três módulos do marcador inicial.
    int inicio = 3 + i * 7;
    // -1 indica que nenhuma entrada da tabela correspondeu ao grupo lido.
    int encontrado = -1;

    // Testar os dez padrões possíveis; comparar somente os sete módulos do dígito.
    for (int d = 0; d < 10; d++) {
      if (strncmp(codigo + inicio, L_CODE[d], 7) == 0) {
        // O índice da tabela é o dígito; somar '0' restaura sua forma de caractere.
        encontrado = d;
        identificador[i] = encontrado + '0';
        break;
      }
    }

    // Uma sequência ausente da tabela invalida o candidato inteiro.
    if (encontrado == -1) return 1;
  }

  // 4. Decodificar os quatro últimos dígitos.
  for (int i = 4; i < TAM_IDENTIFICADOR; i++) {
    // Índice 36: primeiro módulo após o separador central.
    // Subtrair 4 faz a contagem de grupos recomeçar em zero na metade direita.
    int inicio = 36 + (i - 4) * 7;
    int encontrado = -1;

    // Mesmo processo da esquerda, mas consultando os padrões R_CODE.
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
  // Só depois de recuperar os oito dígitos a string está completa.
  identificador[TAM_IDENTIFICADOR] = '\0';
  
  // 6. Validar o identificador recuperado.
  // Reutiliza a validação original, incluindo o DV, para rejeitar códigos incoerentes.
  if (validar_identificador(identificador) != 0) {
    return 1;
  }
  
  // 7. Retornar o resultado.
  return 0;
}