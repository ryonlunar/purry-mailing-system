#include "stdio.h"
#include "modules/ADT/mesinkarakter.h"
#include "modules/ADT/mesinkata.h"
#include "modules/ADT/user.h"
#include "modules/ADT/listuserstatik.h"
#include "modules/ADT/listdindraft.h"
#include "modules/ADT/prioqueue.h"
#include "modules/Menu/userAuth.h"
#include "modules/Menu/load.h"
#include "modules/Menu/buatdraft.h"

#define RED   "\x1B[31m"
#define GRN   "\x1B[32m"
#define YEL   "\x1B[33m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define CYN   "\x1B[36m"
#define WHT   "\x1B[37m"
#define RESET "\x1B[0m"

int main(){

    //variable declarations
    boolean end_of_program = false;
    User current_user;
    createEmptyUser(&current_user);
    PrioQueue daftar_inbox;

    //load config file at start
    loadUI();

    //initialize commands
    Word commands[100]; //ini nanti bakal ditambah lagi seiring bertambahnya command
    cpyStringToWord("quit", &commands[0], false);
    cpyStringToWord("register", &commands[1], false);
    cpyStringToWord("login", &commands[2], false);
    cpyStringToWord("logout", &commands[3], false);
    cpyStringToWord("draft", &commands[4], false);
    cpyStringToWord("inbox", &commands[5], false);
    cpyStringToWord("status_kepentingan", &commands[6], false);
    cpyStringToWord("save", &commands[7], false);
    cpyStringToWord("load", &commands[8], false);

    while (!end_of_program){
        
        int func_id = -1; //func_id menyesuaikan index dari array commands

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
                    func_id = i;
                }
            }
        }

        else{
            printf("Command tidak valid\n");
        }
        
        switch (func_id)
        {

        case 0:
            end_of_program = true;
            break;
        
        case 1:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda telah login pada" GRN "%s" RESET "untuk sesi ini\n", current_user.email.TabWord);
                break;
            }
            ADV();
            uRegister(user_data.contents, &n_user);
            break;

        case 2:
            ADV();
            uLogin(user_data.contents, &n_user, &current_user);
            break;
        
        case 3:
            uLogout(&current_user);
            break;
        
        case 4:
            onOpenDraftEmail(current_user, user_data, n_user, &daftar_inbox);
            break;

        default:
            break;
        }
        ADV();
    }

    fclose(stdin);

    return 0;
}