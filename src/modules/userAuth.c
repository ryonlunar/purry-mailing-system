#include "mesinkata.h"
#include "userAuth.h"
#include <stdio.h>
#include <stdlib.h>


void uRegister();

void uLogin();

void uLogout();

boolean EmailValidRegex(char *regex, Word email){
    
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

