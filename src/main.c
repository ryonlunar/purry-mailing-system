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
#include "modules/Menu/inbox.h"
#include "modules/Menu/statuskepentingan.h"
#include "modules/Menu/save.h"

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
    StatusKepentingan status_kepentingan;
    ListDin starred_email;

    //load config file at start
    loadUI();
    
    //clear stdin
    while ((getchar()) != '\n');

    // printListDin(draft_email_data);
    // printList(user_data);

    // printf("currentChar: %c\n", currentChar);
    // printf("currentWord: %s\n", currentWord.TabWord);

    //fetch data status_kepentingan
    initStatusKepentingan(&status_kepentingan);
    updateStatusKepentingan(&status_kepentingan, draft_email_data);

    //fetch starred email after loading
    CreateListDin(&starred_email, listLengthDin(draft_email_data));
    for (int i = 0; i < listLengthDin(draft_email_data); i++){
        if (draft_email_data.buffer[i].star){
            insertLastDin(&starred_email, draft_email_data.buffer[i]);
        }
    }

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
    cpyStringToWord("notfikasi", &commands[9], false);

    //debugging commands
    cpyStringToWord("displayls", &commands[10], false);
    cpyStringToWord("displaydin", &commands[11], false);
    cpyStringToWord("user", &commands[12], false);

    while (!end_of_program){
        
        int func_id = -1; //func_id menyesuaikan index dari array commands

        int wordcount = 0;

        printf(">> [~] ");
        STARTWORD();

        while (!EndWord){
            
            lowerCase(currentWord.TabWord);
            wordcount++;
            ADVWORD();

        }

        if (wordcount == 1 && currentWord.Length > 1){
            for (int i = 0; i < 100; i++){
                if(strcomp(commands[i].TabWord, currentWord.TabWord, currentWord.Length)){
                    func_id = i;
                    break;
                }
            }
        }

        else{
            printf("Command tidak valid\n");
        }

        //clear stdin
        while ((getchar()) != '\n');

        switch (func_id)
        {

        case 0:
            end_of_program = true;
            break;
        
        case 1:
            if (!strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda telah login pada " GRN "%s" RESET " untuk sesi ini\n", current_user.email.TabWord);
                break;
            }
            uRegister(user_data.contents, &n_user);
            break;

        case 2:
            uLogin(user_data.contents, &n_user, &current_user);
            break;
        
        case 3:
            uLogout(&current_user);
            break;
        
        case 4:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            onOpenDraftEmail(current_user, user_data, n_user, &daftar_inbox);
            updateStatusKepentingan(&status_kepentingan, draft_email_data);
            break;
        
        case 5:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            mainInbox(current_user, user_data, n_user, &daftar_inbox, &starred_email);
        
        case 6:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            displayStatusKepentingan(status_kepentingan, n_user);
            break;
        
        case 7:
            if (strcomp("0", current_user.id.TabWord, current_user.id.Length)){
                printf("Maaf, Anda belom login untuk sesi ini\n");
                break;
            }
            saveUI();
            break;
        
        case 8:
            // loadUI();
            break;
        
        case 9:
            // notifikasiUI();
            break;

        //debugging commands
        case 10:
            printList(user_data);
            printf("\n");
            break;
        
        case 11:
            printListDin(draft_email_data);
            printf("\n");
            break;
        
        case 12:
            printf("Current User ID: ");
            printWord(current_user.id);
            printf("\nCurrent User Email: ");
            printWord(current_user.email);
            printf("\nCurrent User Password: ");
            printWord(current_user.password);
            printf("\n");
            break;

        default:
            printf("Command tidak ditemukan!\n");
            break;
        }
    }

    fclose(stdin);

    return 0;
}