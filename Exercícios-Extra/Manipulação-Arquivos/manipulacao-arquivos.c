#include <stdio.h>

int main(void) {
  // Escrever informações
  FILE *imagem;
  imagem = fopen("imagem.pbm", "w");
  if (imagem == NULL) {
    printf("Erro ao abrir o arquivo\n");
    return 1;
  }

  fprintf(imagem, "P1\n4 3\n0110\n1001\n0110");
  fclose(imagem);

  // Ler e disponibilizar informações
  imagem = fopen("imagem.pbm", "r");
  if (imagem == NULL) {
    printf("Erro na abertura do arquivo\n");
    return 2;
  }

  char formato[3]; fscanf(imagem, "%2s", formato);
  int largura; fscanf(imagem, "%d", &largura);
  int altura; fscanf(imagem, "%d", &altura);

  int brancos = 0, pretos = 0;

  int pixel;
  while (fscanf(imagem, "%1d", &pixel) == 1) {
    if (pixel == 0) {
      brancos++;
    } else {
      pretos++;
    }
  }

  printf("Formato: %s\n", formato);
  printf("Largura: %d\n", largura);
  printf("Altura: %d\n", altura);
  printf("Quantidade de pixels: %d\n", brancos + pretos);
  printf("Pixels brancos: %d\n", brancos);
  printf("Pixels pretos: %d\n", pretos);

  fclose(imagem);

  return 0;
}