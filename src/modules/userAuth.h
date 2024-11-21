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

void createEmptyUser(User *user);

void uRegister(User *user_data, int *n_user);

void uLogin(User *user_data, int *n_user, User *current_user);

void uLogout(User *current_user);

boolean EmailValidRegex(Word email);

boolean isEmailTaken(Word email, User *user_data, int n_user);

boolean passwordValid(Word password);

void incrementID(char *id);

void readUserCFG(User *user_data, int *n_user);

#endif

