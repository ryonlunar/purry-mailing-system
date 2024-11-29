#include "mesinkarakterfile.h"
#include <stdio.h>

char currentCharFILE;
boolean EOPFILE;

static FILE *open_file;
static int retvalFILE;

void STARTFILE(char * path) {
    open_file = fopen(path, "r");
    ADVFILE();
}
void ADVFILE() {
    retvalFILE = fscanf(open_file, "%c", &currentCharFILE);
    // printf("%c", currentChar);
    EOPFILE = (retvalFILE == EOF);
    // printf("%c", currentChar);
    if (EOPFILE) fclose(open_file);
}