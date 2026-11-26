#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
  char texto[61];
  fgets(texto, sizeof(texto), stdin);

  char* pedaco;
  pedaco = strtok(texto, " ");
  
  while (pedaco != NULL) {
    for (int i = 1; i < strlen(pedaco); i++) {
      if (isupper(pedaco[i])) {
        pedaco[i] = tolower(pedaco[i]);
      }
    }

    pedaco[0] = toupper(pedaco[0]);
    printf("%s ", pedaco);
    pedaco = strtok(NULL, " ");
  }

  return 0;
}