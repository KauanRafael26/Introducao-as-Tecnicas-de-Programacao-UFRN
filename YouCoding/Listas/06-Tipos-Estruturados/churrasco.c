#include <stdio.h>

typedef struct racha {
  char nome[100];
  double preco;
  int qtd;
} Item;


int main(void) {
  Item produto;
  double total = 0;

  int x = 1;
  while(x == 1) {
    scanf("%99s", produto.nome);
    scanf("%lf", &produto.preco);
    scanf("%d", &produto.qtd);

    total += produto.preco * produto.qtd;

    scanf("%d", &x);
  }

  int pessoas; scanf("%d", &pessoas);
  printf("Valor: R$ %.2f\n", total);
  printf("Divisão R$ %.2f para cada participante.\n", total / pessoas);

  return 0;
}