// Struct da imagem e protótipos das funções
// Interface do módulo de imagens PBM, compartilhada pelo gerador e extrator.
// Guarda de inclusão: impede a redefinição da estrutura e das declarações.
#ifndef PBM_H
#define PBM_H

// Matriz dinâmica organizada por linhas: pixels[linha][coluna].
// No formato PBM, 0 representa branco e 1 representa preto.
typedef struct {
  // Número de colunas da matriz.
  int largura;
  // Número de linhas da matriz.
  int altura;
  // Ponteiro para o vetor de ponteiros; cada ponteiro aponta para uma linha.
  int **pixels;
} Imagem;

// Aloca uma imagem branca; retorna NULL se as dimensões ou a alocação falharem.
Imagem *criar_imagem(int largura, int altura);
// Libera todas as alocações da imagem; aceita NULL.
void liberar_imagem(Imagem *imagem);
// Escreve PBM P1; 0 = sucesso, 1 = erro. Não libera a imagem recebida.
int salvar_pbm(const Imagem *imagem, const char *nome_arquivo);
// Carrega PBM P1; retorna a imagem alocada ou NULL em caso de falha.
// A imagem retornada deve ser liberada pelo chamador.
Imagem *ler_pbm(const char *nome_arquivo);

// Fim da guarda de inclusão do módulo PBM.
#endif