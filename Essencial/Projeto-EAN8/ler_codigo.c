// Programa principal de extração
// EXTRATOR | Fluxo: argumento -> leitura PBM -> busca por linha -> decodificação.
// stdio.h: saída; string.h: reconhecimento de --help.
// Os módulos compartilhados validam a imagem, decodificam e informam erros.
#include <stdio.h>
#include <string.h>
#include "ean8.h"
#include "pbm.h"
#include "util.h"

/*
 * EXTRATOR.1 — Localização e recuperação do identificador EAN-8.
 * imagem: matriz PBM válida; identificador: buffer de pelo menos nove bytes.
 * Retorno: 0 = identificador válido encontrado; 1 = nenhuma linha válida.
 * Procura um código orientado horizontalmente, com barras verticais.
 * Supõe que a linha candidata não tenha marcas pretas externas ao código.
 * Não libera nem modifica a imagem; só escreve o resultado no buffer.
 */
int extrair_codigo(const Imagem *imagem, char *identificador) {
  // Buffer local para os 67 módulos recuperados, mais o terminador '\0'.
  char codigo[TAM_CODIGO + 1];

  // 1. Percorrer as linhas da imagem.
  // Examinar as linhas até achar uma que contenha um código totalmente válido.
  for (int i = 0; i < imagem->altura; i++) {
    // -1 indica que ainda não foi encontrado nenhum pixel preto na linha.
    int inicio = -1;
    int fim = -1;

    // 2. Localizar o primeiro e o último pixel preto.
    // O EAN-8 começa e termina com módulo preto; isso delimita o candidato.
    for (int j = 0; j < imagem->largura; j++) {
      if (imagem->pixels[i][j] == 1) {
        // inicio é atualizado só na primeira ocorrência; fim, em todas elas.
        if (inicio == -1) inicio = j;
        fim = j;
      }
    }

    // Linhas inteiramente brancas não podem conter o código: ir à próxima.
    if (inicio == -1) continue;

    // 3. Calcular a largura do código de barras.
    // +1 inclui ambos os pixels extremos no comprimento total do candidato.
    int largura_codigo = fim - inicio + 1;

    // 4. Determinar a quantidade de pixels por módulo.
    // Um EAN-8 ocupa exatamente 67 módulos de mesma largura em pixels.
    // Se a divisão não for exata, descartar a linha.
    if (largura_codigo % TAM_CODIGO != 0) continue;
    // A divisão revela a escala horizontal, sem depender do valor padrão do gerador.
    int pixels_por_modulo = largura_codigo / TAM_CODIGO;

    // 5. Recuperar os 67 módulos.
    // Indicador de uniformidade da linha candidata, reiniciado a cada linha.
    int modulo_valido = 1;

    for (int k = 0; k < TAM_CODIGO; k++) {
      // Calcular a primeira coluna do módulo k e obter seu pixel de referência.
      int coluna = inicio + k * pixels_por_modulo;
      int pixel = imagem->pixels[i][coluna];
      
      // Verificar os demais pixels do módulo.
      // A contagem começa em 1: o primeiro pixel já foi lido.
      // Se a escala for 1, o laço não precisa executar nenhuma iteração.
      for (int p = 1; p < pixels_por_modulo; p++) {
        if (pixel != imagem->pixels[i][coluna + p]) {
          // Qualquer diferença invalida o módulo e interrompe o laço interno.
          modulo_valido = 0;
          break;
        }
      }
      // Interromper também a recuperação dos módulos da linha inválida.
      if (!modulo_valido) break;

      // Armazenar o módulo recuperado.
      // Converter o pixel inteiro para o caractere correspondente da sequência.
      codigo[k] = pixel + '0';
    }

    // Descartar a linha se algum módulo não tiver pixels uniformes.
    if (!modulo_valido) continue;
    // Finalizar a string somente após recuperar os 67 módulos.
    codigo[TAM_CODIGO] = '\0';

    // 6. Decodificar e validar o identificador.
    // O módulo EAN-8 verifica marcadores, padrões dos dígitos e DV.
    // Um candidato inválido não encerra a busca: outras linhas podem ser válidas.
    if (decodificar_ean8(codigo, identificador) != 0) continue;

    // 7. Retornar o resultado.
    // O buffer identificador agora contém os oito dígitos válidos.
    return 0;
  }

  // Todas as linhas foram examinadas sem encontrar um identificador válido.
  return 1;
}

/*
 * EXTRATOR.2 — Ajuda de linha de comando.
 * programa recebe argv[0]; a função descreve o uso e os retornos em stdout.
 * static mantém a função restrita a este arquivo.
 */
static void exibir_ajuda(const char *programa) {
  // Título e finalidade do extrator.
  printf("EXTRATOR DE CÓDIGOS DE BARRAS EAN-8\n\n");

  printf("Localiza e decodifica um código EAN-8 "
         "presente em uma imagem PBM (P1).\n\n");

  // Sintaxe de execução: somente um caminho de entrada é obrigatório.
  printf("USO:\n");
  printf("  %s <arquivo>\n\n", programa);

  printf("ARGUMENTOS:\n");
  printf("  arquivo\n");
  printf("    Caminho da imagem PBM a ser analisada.\n\n");

  // Opção de ajuda, usada sem o argumento do arquivo.
  printf("OPÇÕES:\n");
  printf("  --help    Exibe esta mensagem de ajuda.\n\n");

  // Exemplos de caminhos relativos ao diretório atual.
  printf("EXEMPLOS:\n");
  printf("  %s codigo.pbm\n", programa);
  printf("  %s exemplos/teste.pbm\n\n", programa);

  // A saída normal é o identificador completo, não um valor convertido em int.
  printf("SAÍDA:\n");
  printf("  Identificador EAN-8 de 8 dígitos, "
         "incluindo o dígito verificador.\n\n");

  // Os três códigos permitem distinguir sucesso, falha de entrada e ausência de EAN-8.
  printf("CÓDIGOS DE RETORNO:\n");
  printf("  0    Execução bem-sucedida.\n");
  printf("  1    Argumentos ou arquivo inválidos.\n");
  printf("  2    Nenhum EAN-8 válido encontrado.\n");

  // Documentar as hipóteses geométricas e o único formato de imagem suportado.
  printf("\nOBSERVAÇÕES:\n");
  printf("  O código deve estar orientado horizontalmente,\n");
  printf("  com barras verticais e módulos uniformes.\n");
  printf("  Apenas imagens PBM no formato P1 são suportadas.\n");
}

/*
 * EXTRATOR.3 — Programa principal.
 * argc inclui argv[0]; argv[1] deve conter o caminho da imagem ou --help.
 * Retorno: 0 = sucesso; 1 = argumentos/leitura inválidos; 2 = código não encontrado.
 * Coordena leitura, extração, liberação de memória e apresentação do resultado.
 */
int main(int argc, char *argv[]) {
  // Reconhecer a ajuda antes de tentar abrir argv[1] como arquivo.
  if (argc == 2 && strcmp(argv[1], "--help") == 0) {
    exibir_ajuda(argv[0]);
    return 0;
  }

  // 1. Verificar a quantidade de argumentos.
  // Distinguir arquivo ausente de quantidade excessiva de argumentos.
  // A função informar_erro usa stderr e sugere a ajuda quando recebe argv[0].
  if (argc != 2) {
    if (argc < 2) {
      informar_erro("Arquivo de entrada não informado.\n"
                    "Forneça o caminho de uma imagem PBM.",
                    argv[0]);
    } else {
      informar_erro("Quantidade excessiva de argumentos.\n"
                    "Informe apenas um arquivo PBM.",
                    argv[0]);
    }

    return 1;
  }

  // 2. Ler o arquivo PBM.
  // Carregar e validar o conteúdo P1 por meio do módulo PBM.
  Imagem *imagem = ler_pbm(argv[1]);

  // 3. Verificar se a imagem foi carregada.
  // NULL representa falha genérica; não atribuir uma causa específica sem evidência.
  if (imagem == NULL) {
    fprintf(stderr, "Arquivo: %s\n", argv[1]);

    informar_erro("Não foi possível carregar a imagem PBM.\n"
                  "Verifique se o arquivo existe, é acessível, "
                  "está no formato P1 válido e respeita os limites "
                  "de dimensões. Verifique também a memória disponível.",
                  NULL);

    return 1;
  }

  // 4. Declarar a string do identificador.
  // Oito caracteres mais o terminador; uma string preserva zeros à esquerda.
  char identificador[TAM_IDENTIFICADOR + 1];

  // 5. Extrair o identificador.
  // Buscar o identificador e armazenar o status sem perder o resultado recuperado.
  int extracao = extrair_codigo(imagem, identificador);

  // 6. Liberar a imagem.
  // Liberar a matriz em qualquer resultado de extração, antes de sair de main.
  liberar_imagem(imagem);

  // 7. Verificar o resultado da extração.
  // O arquivo foi lido, mas nenhuma linha contém um EAN-8 válido.
  if (extracao != 0) {
    informar_erro("Nenhum código EAN-8 válido encontrado na imagem.\n"
                  "Verifique a orientação do código, a uniformidade "
                  "dos módulos e a validade do identificador.",
                  NULL);

    return 2;
  }

  // 8. Exibir o identificador.
  // Imprimir exclusivamente o identificador em stdout para permitir automação.
  printf("%s\n", identificador);

  // A leitura e a decodificação foram bem-sucedidas.
  return 0;
}