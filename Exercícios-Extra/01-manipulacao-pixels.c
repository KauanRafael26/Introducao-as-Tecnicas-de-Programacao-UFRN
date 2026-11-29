#include <stdio.h>
#include <stdlib.h>

void exibir(const int *v, int n);
void inverter(int *v, int n);

int main(void) {
  int n;
  if (scanf("%d", &n) != 1 || n < 1 || n > 1000) {
    printf("Erro: quantidade invalida.\n");
    return 1;
  }

  int *vetor = malloc(sizeof(int) * n);
  if (vetor == NULL) {
    printf("Erro: alocacao de memoria mal-sucedida.\n");
    return 2;
  }

  for (int i = 0; i < n; i++) {
    int x;
    if (scanf("%d", &x) != 1 || (x != 0 && x != 1)) {
      printf("Erro: pixel invalido.\n");
      free(vetor);
      return 3;
    }

    *(vetor + i) = x;
  }

  printf("Original: ");
  exibir(vetor, n);

  inverter(vetor, n);

  printf("Invertido: ");
  exibir(vetor, n);

  free(vetor);

  return 0;
}

void exibir(const int *v, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", *(v + i));
  }
  printf("\n");
}

void inverter(int *v, int n) {
  for (int i = 0; i < n; i++) {
    *(v + i) = !*(v + i);
  }
}