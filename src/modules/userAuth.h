#ifndef __USERAUTH_H__
#define __USERAUTH_H__

#include "mesinkata.h"
#include <stdlib.h>

typedef struct 
{
    Word id;
    Word email;
    Word password;
}User;

void uRegister();

void uLogin();

void uLogout();

boolean EmailValidRegex(char *regex, Word email);

boolean isEmailTaken(Word email, User *user_data, int n_user);

boolean passwordValid(Word password);

void incrementID(char *id);

void readUserCFG(User *user_data, int *n_user);

#endif

