#include "mesinkata.h"
#include "userAuth.h"
#include <stdio.h>
#include <stdlib.h>

void createEmptyUser(User *user){
    cpyStringToWord("0", &user->id, false);
    cpyStringToWord("", &user->email, false);
    cpyStringToWord("", &user->password, false);
};

void uRegister(User *user_data, int *n_user){
    
    //register function

    User new_user;
    Word word_input;
    boolean valid_email = false;
    boolean valid_pass = false;

    while (!valid_email){
        
        printf("Masukkan email address:\n");

        STARTWORD();

        cpyStringToWord("", &word_input, false);

        int wordcount = 0;

        while (!EndWord){

            cpyStringToWord(currentWord.TabWord, &word_input, false);
            
            wordcount++;
            
            ADVWORD();

        }

        if (wordcount == 1){
            char *regex = "";
            if (EmailValidRegex(word_input)){
                if (!isEmailTaken(word_input, user_data, *n_user)){
                    
                    cpyStringToWord(word_input.TabWord, &new_user.email, true);
                    
                    *n_user += 1;
                    intToChar(*n_user, new_user.id.TabWord);

                    valid_email = true;
                }
                else{
                    printf("Maaf, email address %s sudah terdaftar :(. Harap pilih email address yang lain.\n", word_input.TabWord);
                }
            }
            else{
                printf("Maaf input email ini tidak valid!\n");
            };
        }


    }

    while (!valid_pass)
    {
        int wordcount = 0;

        printf("Masukkan password:\n");

        STARTWORD();

        while(!EndWord){
            
            cpyStringToWord(currentWord.TabWord, &word_input, false);

            wordcount++;

            ADVWORD();
        }

        if (wordcount == 1){
            if (passwordValid(word_input)){
                cpyStringToWord(word_input.TabWord, &new_user.password, true);
                valid_pass = true;
            }
            else{
                printf("Password tidak valid, password harus kurang dari 20 karakter\n");
            }
        }
    }
    
    //append new user to user_data
    user_data[*n_user] = new_user;
    *n_user++;

};

void uLogin(User *user_data, int *n_user, User *current_user){
    
    if (current_user->id.TabWord != "0"){
        printf("Anda sudah login di %s pada sesi ini!\n", current_user->email.TabWord);
        return;
    }

    boolean valid_email = false;
    boolean valid_pass = false;
    Word word_input_email, word_input_pass;

    while (!valid_email && !valid_pass){
        
        printf("Masukkan email address:\n");

        STARTWORD();
        
        cpyStringToWord("", &word_input_email, false);
        
        int wordcount_email = 0;

        while (!EndWord){
                
                cpyStringToWord(currentWord.TabWord, &word_input_email, false);
                
                wordcount_email++;
                
                ADVWORD();
        }

        printf("Masukkan password:\n");

        STARTWORD();
        
        cpyStringToWord("", &word_input_pass, false);
        
        int wordcount_pass = 0;

        while (!EndWord){
                
                cpyStringToWord(currentWord.TabWord, &word_input_pass, false);
                
                wordcount_pass++;
                
                ADVWORD();
        }
        
        if (wordcount_email == 1 && wordcount_pass == 1){
            for (int i = 0; i < *n_user; i++){
                if (strcomp(user_data[i].email.TabWord, word_input_email.TabWord, word_input_email.Length)){
                    valid_email = true;
                    if (strcomp(user_data[i].password.TabWord, word_input_pass.TabWord, word_input_pass.Length)){
                        cpyStringToWord(user_data[i].id.TabWord, &current_user->id, true);
                        cpyStringToWord(user_data[i].email.TabWord, &current_user->email, true);
                        cpyStringToWord(user_data[i].password.TabWord, &current_user->password, true);
                        valid_pass = true;
                    }
                }
            }
            if (valid_email && valid_pass){
                printf("Login berhasil!\n");
            }
            else{
                printf("Email atau password salah!\n");
            }
        }
        else{
            printf("Input email atau password tidak valid!\n");
        }

    }

};

void uLogout(User *current_user){
    if (current_user->id.TabWord == "0"){
        printf("Anda belum login!\n");
        return;
    }
    cpyStringToWord("0", &current_user->id, false);
    cpyStringToWord("", &current_user->email, false);
    cpyStringToWord("", &current_user->password, false);
    printf("Logout berhasil!\n");
};

boolean EmailValidRegex(Word email){
    
    /* the regex in question:
    ^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$
    */

    if (email.Length > 255){
        return false;
    }

    int i = email.Length-1;
    int count_TDC = 0;
    
    int status = 2;

    /* status indiciates which chunk of the regex to be validated
    0 is for username
    1 is for domain
    2 is for TLD */

    while (i != -1){

        char val = email.TabWord[i];

        if (val == '.' && status == 2){  
            status = 1;
        }

        else if (val == '@' &&  status == 1){
            status = 0;
        }

        switch (status)
        {
        case 0:
            
            if (((val < 'A') || (val > 'Z')) &&
            ((val < 'a') || (val > 'z')) &&
            ((val < '0') || (val > '9')) && 
            (val != '_') && 
            (val != '+') && 
            (val != '-') && 
            (val != '.') && 
            (val != '%')) {return false;}   
            break;
        
        case 1:
            
            if (((val < 'A') || (val > 'Z')) &&
            ((val < 'a') || (val > 'z')) &&
            ((val < '0') || (val > '9')) && 
            (val != '-') && 
            (val != '.')) {return false;}  
            break;

        case 2:
            count_TDC++;
            if ((val < 'a' || val > 'z') &&
            (val < 'A' || val > 'Z')
            ) {return false;}
            break;

        default:
            break;
        }

        i--;
    }

    if (count_TDC < 2){
        return false;
    }

    return true;
};

boolean isEmailTaken(Word email, User *user_data, int n_user){
    for (int i = 0; i < n_user; i++){
        if (strcomp(user_data[i].email.TabWord, email.TabWord, email.Length)){
            return true;
        }
    }
    return false;
};

boolean passwordValid(Word password){
    boolean valid = password.Length > 20 ? false : true;
    return valid;
};

void incrementID(char *id){

};

void readUserCFG(User *user_data, int *n_user){
    int i = 0;
    FILE  *fptr;
    char data[NMax];
    fptr = fopen("../../config/pengguna.config", "r+");
    if (fptr == NULL){
        printf("Error opening file\n");
    }
    else{
        
        fgets(data, sizeof(data), fptr);
        *n_user = atoi(data); //get amount of users

        while (fgets(data, sizeof(data), fptr))
        {
            cpyStringToWord(data, &user_data[i].id, true); //get user id
            fgets(data, sizeof(data), fptr);
            cpyStringToWord(data, &user_data[i].email, true); //get user email
            fgets(data, sizeof(data), fptr);
            cpyStringToWord(data, &user_data[i].password, true); //get user password
            i++;
        }
    }

    // UNCOMMENT DOWN BELOW TO DEBUG THE PARSING FUNCTION, IT SHOULD BE FINE BUT I DONT KNOW
    // for (int j = 0; j < i; j++){
    //     // printf("user_data[%d].id = %s\n", j, user_data[j].id.TabWord);
    //     printf("user_data[%d].id = ", j);
    //     for (int k = 0; k < user_data[j].id.Length; k++){
    //         printf("%c", user_data[j].id.TabWord[k]);
    //     }
    //     printf("\n");
    //     // printf("user_data[%d].email = %s\n", j, user_data[j].email.TabWord);
    //     printf("user_data[%d].email = ", j);
    //     for (int k = 0; k < user_data[j].email.Length; k++){
    //         printf("%c", user_data[j].email.TabWord[k]);
    //     }
    //     printf("\n");
    //     // printf("user_data[%d].password = %s\n", j, user_data[j].password.TabWord);
    //     printf("user_data[%d].password = ", j);
    //     for (int k = 0; k < user_data[j].password.Length; k++){
    //         printf("%c", user_data[j].password.TabWord[k]);
    //     }
    //     printf("\n");
    // }
};

