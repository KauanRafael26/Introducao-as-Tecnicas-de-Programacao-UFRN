// Criação, leitura, escrita e liberação de imagens
// MÓDULO PBM | Gerenciamento da matriz de pixels e arquivos no formato P1.
// stdlib.h: alocação dinâmica; stdio.h: entrada/saída; ctype.h: espaços.
// util.h: conversão segura das dimensões lidas como texto.
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "pbm.h"
#include "util.h"

// Limites adotados pelo projeto para controlar a memória consumida.
// São compartilhados indiretamente: gerador e leitor chamam criar_imagem().
#define MAX_DIMENSAO 10000
#define MAX_PIXELS 10000000

/*
 * PBM.1 — Criação de uma imagem branca em memória.
 * largura: número de colunas; altura: número de linhas.
 * Retorna um ponteiro para Imagem ou NULL se não for possível criá-la.
 * A estrutura, o vetor de ponteiros e cada linha são alocados separadamente.
 * Quem recebe uma imagem válida deve posteriormente chamar liberar_imagem().
 */
Imagem *criar_imagem(int largura, int altura) {
  // 1. Validar as dimensões.
  // Validar primeiro as dimensões positivas para evitar divisão por zero.
  if (largura <= 0 || altura <= 0) return NULL;

  // Verificar a área por divisão evita multiplicar dimensões potencialmente enormes.
  // O limite de 10 milhões de pixels também restringe a memória da matriz.
  if (largura > MAX_DIMENSAO ||
      altura > MAX_DIMENSAO ||
      largura > MAX_PIXELS / altura) {
    return NULL;
  }

  // 2. Alocar a estrutura Imagem.
  // malloc reserva espaço para os campos da estrutura, não para os pixels.
  Imagem *imagem = malloc(sizeof(Imagem));

  if (imagem == NULL) return NULL;

  // 3. Armazenar a largura e a altura.
  imagem->largura = largura;
  imagem->altura = altura;

  // 4. Alocar o array de ponteiros para as linhas.
  // Reservar altura ponteiros do tipo int *, um para cada linha.
  imagem->pixels = malloc(altura * sizeof(int *));

  if (imagem->pixels == NULL) {
    // Se o vetor falhar, desfazer a única alocação já concluída.
    free(imagem);
    return NULL;
  }

  // 5. Alocar os pixels de cada linha.
  for (int i = 0; i < altura; i++) {
    // calloc reserva largura inteiros e os inicializa com zero (pixels brancos).
    imagem->pixels[i] = calloc(largura, sizeof(int));

    if (imagem->pixels[i] == NULL) {
      // Falha parcial: liberar somente as linhas que já foram criadas, de 0 a i-1.
      for (int j = 0; j < i; j++) {
        free(imagem->pixels[j]);
      }

      // Em seguida liberar o vetor de ponteiros e, por último, a estrutura.
      free(imagem->pixels);
      free(imagem);

      return NULL;
    }
  }

  // 6. Retornar o ponteiro para a imagem.
  return imagem;
}

/*
 * PBM.2 — Destruição da imagem.
 * Libera os níveis de alocação na ordem inversa da criação.
 * Aceita NULL; após a liberação, o ponteiro original não deve ser acessado.
 */
void liberar_imagem(Imagem *imagem) {

  // 1. Verificar se imagem é NULL.
  if (imagem == NULL) return;

  // 2. Liberar cada linha da matriz.
  // As linhas são blocos independentes e precisam ser liberadas individualmente.
  for (int i = 0; i < imagem->altura; i++) {
    free(imagem->pixels[i]);
  }

  // 3. Liberar o array de ponteiros.
  // Só liberar o vetor após liberar os blocos apontados por ele.
  free(imagem->pixels);

  // 4. Liberar a estrutura Imagem.
  free(imagem);
}

/*
 * PBM.3 — Gravação de uma imagem no formato PBM ASCII (P1).
 * imagem: matriz já preenchida; nome_arquivo: caminho de destino.
 * Retorno: 0 = gravação concluída; 1 = falha de abertura, escrita ou fechamento.
 * const indica que a função não precisa modificar os campos da imagem.
 * A função não libera a matriz; essa responsabilidade permanece com o chamador.
 */
int salvar_pbm(const Imagem *imagem, const char *nome_arquivo) {
  // 1. Abrir o arquivo para escrita.
  FILE *arquivo;
  // Modo "w": cria o arquivo ou trunca o existente.
  // O gerador deve solicitar autorização antes de chamar esta função.
  arquivo = fopen(nome_arquivo, "w");

  // 2. Verificar se o arquivo foi aberto.
  if (arquivo == NULL) {
    return 1;
  }

  // 3. Escrever o cabeçalho PBM.
  // Cabeçalho: identificador do formato P1, largura e altura, nessa ordem.
  // fprintf retorna valor negativo se ocorrer falha de escrita.
  if (fprintf(arquivo, "P1\n%d %d\n", imagem->largura, imagem->altura) < 0) {
    fclose(arquivo);
    return 1;
  }

  // 4. Escrever os pixels da matriz.
  for (int i = 0; i < imagem->altura; i++) {
    for (int j = 0; j < imagem->largura; j++) {
      // P1 representa cada pixel por um caractere ASCII 0 ou 1.
      // Não é necessário separar os pixels individuais por espaços.
      if (fprintf(arquivo, "%d", imagem->pixels[i][j]) < 0) {
        fclose(arquivo);
        return 1;
      }
    }

    // Uma quebra de linha organiza visualmente cada linha da matriz no arquivo.
    if (fprintf(arquivo, "\n") < 0) {
      fclose(arquivo);
      return 1;
    }
  }

  // 5. Fechar o arquivo.
  // fclose também pode falhar ao descarregar os dados pendentes no arquivo.
  if (fclose(arquivo) == EOF) return 1;

  // 6. Retornar o resultado da operação.
  return 0;
}

/*
 * PBM.4 — Leitura de um caractere significativo do PBM.
 * Função interna (static): descarta espaços e comentários iniciados por '#'.
 * Retorna o próximo caractere útil ou EOF se a leitura terminar.
 * O tipo int permite representar todos os valores de byte e o marcador EOF.
 */
static int proximo_caractere_pbm(FILE *arquivo) {
  int caractere;

  while ((caractere = fgetc(arquivo)) != EOF) {
    // isspace reconhece espaços, tabulações e quebras de linha.
    if (isspace(caractere)) {
      continue;
    }

    if (caractere == '#') {
      // Consumir o restante do comentário até a quebra de linha ou EOF.
      while ((caractere = fgetc(arquivo)) != '\n' && caractere != EOF) {
        // Ignorar o comentário.
      }

      // Retomar a procura por um caractere que faça parte dos dados.
      continue;
    }

    return caractere;
  }

  return EOF;
}

/*
 * PBM.5 — Leitura de uma dimensão positiva do cabeçalho.
 * arquivo: fluxo posicionado antes da dimensão; valor: endereço do resultado.
 * Retorno: 0 = inteiro positivo lido; 1 = dimensão malformada ou inválida.
 * Função interna; reaproveita converter_inteiro() do módulo util.
 */
static int ler_dimensao_pbm(FILE *arquivo, int *valor) {
  // Buffer com espaço para até 31 caracteres e o terminador da string.
  char texto[32];
  int i = 0;

  // Localizar o primeiro caractere útil, ignorando espaços e comentários.
  int caractere = proximo_caractere_pbm(arquivo);

  // 1. Armazenar os dígitos na string.
  while (caractere >= '0' && caractere <= '9') {
    // Impedir escrita fora dos limites do vetor texto.
    if (i >= 31) return 1;

    // Guardar o dígito atual e avançar para o caractere seguinte.
    texto[i++] = (char) caractere;
    caractere = fgetc(arquivo);
  }

  // 2. Verificar se a leitura foi válida.
  // Exigir ao menos um dígito e um separador válido depois do número.
  if (i == 0 || (!isspace(caractere) && caractere != '#')) {
    return 1;
  }

  // 3. Devolver o marcador de comentário ao arquivo.
  // ungetc recoloca '#' no fluxo para a próxima chamada ignorar todo o comentário.
  if (caractere == '#' && ungetc(caractere, arquivo) == EOF) {
    return 1;
  }

  // 4. Finalizar a string.
  texto[i] = '\0';

  // 5. Converter e validar a dimensão.
  // Rejeitar valores não representáveis por int e dimensões não positivas.
  if (converter_inteiro(texto, valor) != 0 || *valor <= 0) {
    return 1;
  }

  return 0;
}

/*
 * PBM.6 — Carregamento e validação de uma imagem PBM P1.
 * nome_arquivo: caminho do arquivo de entrada.
 * Retorno: Imagem alocada no sucesso, NULL em qualquer falha.
 * Valida cabeçalho, dimensões, quantidade e valores dos pixels.
 * Em caso de falha após a alocação, libera a matriz antes de retornar.
 */
Imagem *ler_pbm(const char *nome_arquivo) {
  // 1. Abrir o arquivo para leitura.
  // O modo "r" abre um arquivo existente para leitura, sem alterar o conteúdo.
  FILE *arquivo = fopen(nome_arquivo, "r");

  // 2. Verificar se o arquivo foi aberto.
  if (arquivo == NULL) return NULL;

  // 3. Ler e validar o formato P1.
  // A assinatura P1 identifica o PBM textual; P4 binário não é suportado.
  if (fgetc(arquivo) != 'P' || fgetc(arquivo) != '1') {
    fclose(arquivo);
    return NULL;
  }

  // Exigir um separador após P1; devolvê-lo para o leitor do cabeçalho.
  int separador = fgetc(arquivo);
  if((!isspace(separador) && separador != '#') || ungetc(separador, arquivo) == EOF) {
    fclose(arquivo);
    return NULL;
  }

  // 4. Ler e validar a largura e a altura.
  int largura, altura;
  // A ordem no cabeçalho é largura e depois altura; ambas devem ser positivas.
  if (ler_dimensao_pbm(arquivo, &largura) != 0 || ler_dimensao_pbm(arquivo, &altura) != 0) {
    fclose(arquivo);
    return NULL;
  }

  // 5. Criar a imagem com criar_imagem().
  // A mesma função usada pelo gerador aplica limites e aloca a matriz.
  Imagem *imagem = criar_imagem(largura, altura);
  if (imagem == NULL) {
    fclose(arquivo);
    return NULL;
  }

  // 6. Ler e validar os pixels.
  for (int i = 0; i < altura; i++) {
    for (int j = 0; j < largura; j++) {
      // Ignorar espaços e comentários enquanto recupera os pixels em ordem.
      int pixel = proximo_caractere_pbm(arquivo);

      // Qualquer outro caractere, inclusive EOF prematuro, invalida a imagem.
      // Liberar os recursos já adquiridos em vez de devolver uma matriz incompleta.
      if (pixel != '0' && pixel != '1') {
        liberar_imagem(imagem);
        fclose(arquivo);
        return NULL;
      }

      // Transformar os caracteres '0' e '1' nos inteiros 0 e 1.
      imagem->pixels[i][j] = pixel - '0';
    }
  }

  // 7. Fechar o arquivo.
  // Depois da quantidade esperada de pixels, só podem restar separadores/comentários.
  // Verificar também erros de leitura e de fechamento do fluxo.
  int extra = proximo_caractere_pbm(arquivo);
  int erro = ferror(arquivo);
  int fechamento = fclose(arquivo);

  // Dados extras ou falhas de E/S impedem que a imagem seja aceita.
  if (extra != EOF || erro || fechamento == EOF) {
    liberar_imagem(imagem);
    return NULL;
  }

  // 8. Retornar o ponteiro para a imagem.
  // O arquivo já foi fechado; a matriz continua disponível para o extrator.
  return imagem;
}