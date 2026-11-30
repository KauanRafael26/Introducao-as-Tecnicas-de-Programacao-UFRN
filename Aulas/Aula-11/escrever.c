#include <stdio.h>

int main(void) {
  FILE *fp;

  fp = fopen("file.txt", "w+");
  fprintf(fp, "This is Madness?\n");

  fclose(fp);

  return 0;
}