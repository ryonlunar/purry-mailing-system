#include <stdio.h>
#include <stdlib.h>
#include "../ADT/mesinkata.h"
#include "userAuth.h"
#include "style.h"

// #define GRN   "\x1B[32m"
// #define RESET "\x1B[0m"

void uRegister(User *user_data, int *n_user){
    
    //register function

    if (*n_user == 20){
        printf("Maaf, user sudah mencapai batas maksimal!\n");
        return;
    }

    User new_user;
    Word word_input;
    boolean valid_email = false;
    boolean valid_pass = false;

    while (!valid_email){

        printf("Masukkan "BRIGHT_GREEN "email address"RESET": ");

        STARTWORD();

        cpyStringToWord("", &word_input, false);

        int wordcount = 0;

        while (!EndWord){

            cpyStringToWord(currentWord.TabWord, &word_input, false);
            
            wordcount++;
            
            ADVWORD();

        }

        if (wordcount == 1){
            if (EmailValidRegex(word_input)){
                if (!isEmailTaken(word_input, user_data, *n_user)){
                    
                    cpyStringToWord(word_input.TabWord, &new_user.email, true);
                    
                    *n_user += 1;
                    intToChar(*n_user, new_user.id.TabWord);

                    valid_email = true;
                }
                else{
                    printf("Maaf, email address "BG_RED BRIGHT_WHITE "%s" RESET" sudah terdaftar :(. Harap pilih email address yang lain.\n\n", word_input.TabWord);
                    //clear stdin
                    while ((getchar()) != '\n');
                }
            }
            else{
                printf(BG_RED BRIGHT_WHITE"Maaf input email ini tidak valid!"RESET"\n\n");
                //clear stdin
                while ((getchar()) != '\n');
            };
        }
        else{
            printf(BG_RED BRIGHT_WHITE"Maaf input email ini melebihi satu kata!"RESET"\n\n"RESET);
            while ((getchar()) != '\n');
        }


    }

    while (!valid_pass)
    {
        
        //clear stdin
        while ((getchar()) != '\n');

        int wordcount = 0;

        printf("Masukkan "BRIGHT_YELLOW"password"RESET": ");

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
                printf(BG_RED BRIGHT_WHITE"Password tidak valid, password harus kurang dari 20 karakter!"RESET"\n\n");
            }
        }
    }

    //clear stdin
    while ((getchar()) != '\n');
    printf(BRIGHT_YELLOW"Registrasi berhasil!"RESET"\n\n");

    printf("new email: "BG_BRIGHT_GREEN BOLD BLU"%s"RESET"\n\n", new_user.email.TabWord);
    // printf("new password: %s\n", new_user.password.TabWord);
    
    intToChar(*n_user, new_user.id.TabWord);
    printf("new user id: %s\n\n", new_user.id.TabWord);
    printf(BG_BRIGHT_GREEN BOLD BLU"Silahkan lakukan login untuk memasuki program"RESET"\n\n");
    //append new user to user_data
    // copyWordwWordFILE(&user_data[*n_user-1].id,&new_user.id);
    cpyStringToWord(new_user.id.TabWord, &user_data[*n_user-1].id, false);
    copyWordwWordFILE(&user_data[*n_user-1].email,&new_user.email);
    copyWordwWordFILE(&user_data[*n_user-1].password,&new_user.password);
    (*n_user)++;

};

void uLogin(User *user_data, int *n_user, User *current_user){
    
    if (!strcomp(current_user->id.TabWord, "0", current_user->id.Length)){
        printf("Maaf, Anda telah login pada " BG_BRIGHT_GREEN BOLD BLU "%s" RESET " untuk sesi ini\n", current_user->email.TabWord);
        return;
    }

    boolean valid_email = false;
    boolean valid_pass = false;
    Word word_input_email, word_input_pass;

    while (!valid_email || !valid_pass){

        printf("Masukkan "BRIGHT_GREEN "email address"RESET": ");

        STARTWORD();
        
        cpyStringToWord(" ", &word_input_email, false);
        
        int wordcount_email = 0;

        while (!EndWord){
                
                cpyStringToWord(currentWord.TabWord, &word_input_email, false);
                
                wordcount_email++;
                
                ADVWORD();
        }

        //clear stdin
        while ((getchar()) != '\n');

        printf("Masukkan "BRIGHT_YELLOW"password"RESET": ");

        STARTWORD();
        
        cpyStringToWord(" ", &word_input_pass, false);
        
        int wordcount_pass = 0;

        while (!EndWord){
                
                cpyStringToWord(currentWord.TabWord, &word_input_pass, false);
                
                wordcount_pass++;
                
                ADVWORD();
        }

        //clear stdin
        while ((getchar()) != '\n');

        if (wordcount_email == 1 && wordcount_pass == 1){;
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
                printf(BG_BRIGHT_GREEN BOLD BLU"Login berhasil!"RESET"\n");
            }
            else{
                printf(BG_BRIGHT_YELLOW BOLD BLU"Email atau password salah!"RESET"\n");
                // printf("is email valid? %d\n", valid_email);
                // printf("The invaid email is: %s\n", word_input_email.TabWord);
                // printf("is password valid? %d\n", valid_pass);
                // printf("The invaid password is: %s\n", word_input_pass.TabWord);
            }
        }
        else{
            printf(BG_RED BRIGHT_WHITE"Input email atau password tidak valid!"RESET"\n");
        }
        printf("\n");

    }

};

void uLogout(User *current_user){
    if (strcomp(current_user->id.TabWord, "0", current_user->id.Length)){
        printf(BG_BRIGHT_YELLOW BOLD BLU"Anda belum login!"RESET"\n\n");
        return;
    }
    cpyStringToWord("0", &current_user->id, false);
    cpyStringToWord("", &current_user->email, false);
    cpyStringToWord("", &current_user->password, false);
    printf("Logout berhasil!\n\n");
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

    boolean status_change = false;

    while (i != -1){

        char val = email.TabWord[i];

        if (val == '.' && status == 2){  
            status = 1;
            status_change = true;
        }

        else if (val == '@' &&  status == 1){
            status = 0;
            status_change = true;
        }

        if (!status_change){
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
    int i = 0;
    while (id[i] != '\0'){
        i++;
    }
    int n = charToInt(id);
    n++;
    intToChar(n, id);
};

