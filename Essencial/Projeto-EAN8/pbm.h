// Struct da imagem e protótipos das funções
#ifndef PBM_H
#define PBM_H

typedef struct {
  int largura;
  int altura;
  int **pixels;
} Imagem;

// Funções para gerar código.
Imagem *criar_imagem(int largura, int altura);
void liberar_imagem(Imagem *imagem);
int salvar_pbm(const Imagem *imagem, const char *nome_arquivo);

// Funções para ler código.
Imagem *ler_pbm(const char *nome_arquivo);

#endif