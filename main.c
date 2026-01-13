#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void printUsage();

#define AT_FDCWD (-100)

int main(int argc, char **argv) {
  if (argc < 3 || strcmp(argv[1], "-h") == 0) {
    printUsage();
  }
  
  if (strcmp(argv[1], "-e") == 0) {
    size_t len = strlen(argv[2]) + strlen(argv[3]) + 1;
    char *newname = malloc(len);
    strcpy(newname, argv[2]);
    strcat(newname, argv[3]);
    renameat(AT_FDCWD, argv[2], AT_FDCWD, newname);
    free(newname);
  } else if (strcmp(argv[1], "-a") == 0) {
    renameat(AT_FDCWD, argv[2], AT_FDCWD, strcat(argv[3], argv[2]));
  } else if (strcmp(argv[1], "-r") == 0) {
    // renameat(AT_FDCWD, argv[2], AT_FDCWD, strcat(argv[3], argv[2]));
  } else {
    renameat(AT_FDCWD, argv[1], AT_FDCWD, argv[2]);
  }
  exit(0);
}

void printUsage() {
  write(1,
        "Usage:   renamer [-a] [-e] <textToAdd>\n\t "
        "renamer [-r] <replacedText> <replaceText>\n",
        83);
  exit(1);
}
