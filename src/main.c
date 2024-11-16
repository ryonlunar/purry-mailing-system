#include "./modules/mesinkarakter.h"
#include "./modules/mesinkata.h"
#include "stdio.h"

int main(){

    STARTWORD();

    while (!EndWord){

        char word;
        
        for (int i = 0; i < currentWord.Length; i++){
            printf("%c", currentWord.TabWord[i]);
        }
        
        printf(" ");

        ADVWORD();

        if(EndWord){
            printf("\n");
        }

    }
}