#include "./modules/mesinkarakter.h"
#include "./modules/mesinkata.h"
#include "stdio.h"


int main(){

    typedef struct 
    {
        int id;
        Word email;
        Word password;
    }User;

    Word commands[3];
    cpyStringToWord("register", &commands[0]);
    cpyStringToWord("login", &commands[1]);
    cpyStringToWord("logout", &commands[2]);
    
    int wordcount = 0;

    STARTWORD();

    while (!EndWord){
        
        lowerCase(currentWord.TabWord);
        wordcount++;
        ADVWORD();

    }

    if (wordcount == 1 && currentWord.Length > 1){
        for (int i = 0; i < 3; i++){

            if(strcomp(commands[i].TabWord, currentWord.TabWord, currentWord.Length)){
                printf("command found\n");
            }
                
            else{
                printf("command not found\n");
            }
            
        }
    }

    else{
        printf("Command tidak valid\n");
    }

    printf("\n");

    return 0;
}