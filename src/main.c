#include "mesinkarakter.h"
#include "mesinkata.h"
#include "userAuth.h"
#include "user.h"
#include "stdio.h"

extern int n_draft_email;
extern int n_user;

int main(){

    User user_data[20];
    int n_user;

    //Placeholder list dinamis data type Email
    //Email *email_data;

    User current_user;
    createEmptyUser(&current_user);

    int func_id; //func_id menyesuaikan index dari array commands
    Word commands[3]; //ini nanti bakal ditambah lagi seiring bertambahnya command
    cpyStringToWord("register", &commands[0], false);
    cpyStringToWord("login", &commands[1], false);
    cpyStringToWord("logout", &commands[2], false);
    
    readUserCFG(user_data, &n_user);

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
        if (n_user == 20){
            printf("Maaf, user sudah mencapai batas maksimal\n");
            break;
        }
        if (current_user.id.TabWord == "0"){
            printf("Maaf, Anda telah login pada %s untuk sesi ini\n", current_user.email.TabWord);
            break;
        }
        uRegister(user_data, &n_user);
        break;

    case 1:
        uLogin(user_data, &n_user, &current_user);
        break;  
    
    case 2:
        uLogout(&current_user);
        break;

    default:
        break;
    }

    return 0;
}