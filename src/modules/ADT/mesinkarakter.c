#include "mesinkarakter.h"
#include <stdio.h>

char currentChar;
boolean EOP;

static FILE *pita;
static int retval;

void START() {
    pita = stdin;
    ADV();
}
void ADV() {
    // printf("masuk\n");
    retval = fscanf(pita, "%c", &currentChar);
    EOP = (currentChar == MARK);
    if (EOP) {
        fflush(stdin);
    };
}