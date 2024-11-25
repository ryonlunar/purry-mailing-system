#include "mesinkarakterfile.h"
#include <stdio.h>

char currentCharFILE;
boolean EOPFILE;

static FILE *open_file;
static int retval;

void STARTFILE() {
    open_file = fopen("../../../config/email.config", "r");
    ADVFILE();
}
void ADVFILE() {
    retval = fscanf(open_file, "%c", &currentCharFILE);
    // printf("%c", currentChar);
    EOPFILE = (retval == EOF);
    // printf("%c", currentChar);
    if (EOPFILE) fclose(open_file);
}