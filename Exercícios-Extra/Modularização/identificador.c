#include <string.h>
#include <ctype.h>

#include "identificador.h"

int verificar(const char *s) {
  int tamanho = strlen(s);

  if (tamanho == 8) {
    for (int i = 0; i < tamanho; i++) {
      if (!isdigit(s[i])) return 0;
    }
    return 1;
  }
  return 0;
}
