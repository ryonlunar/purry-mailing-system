#include "mesinkarakterfile.h"
#include <stdio.h>

char currentChar;
boolean EOP;

static FILE *pita;
static int retval;

void STARTFILE() {
    pita = fopen("../../../config/email.config", "r");
    ADVFILE();
}
void ADVFILE() {
    retval = fscanf(pita, "%c", &currentChar);
    printf("%c", currentChar);
    EOP = (currentChar == EOF);
    // printf("%c", currentChar);
    if (EOP) fclose(pita);
}