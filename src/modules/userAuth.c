#include "mesinkata.h"
#include "stdio.h"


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

boolean EmailValidCFG(Word email);

boolean passwordValid(Word password);

