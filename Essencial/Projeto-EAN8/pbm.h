// Struct da imagem e protótipos das funções
#ifndef PBM_H
#define PBM_H

typedef struct {
  int largura;
  int altura;
  int **pixels;
} Imagem;

Imagem *criar_imagem(int largura, int altura);
void liberar_imagem(Imagem *imagem);
int salvar_pbm(const Imagem *imagem, const char *nome_arquivo);
Imagem *ler_pbm(const char *nome_arquivo);

#endif