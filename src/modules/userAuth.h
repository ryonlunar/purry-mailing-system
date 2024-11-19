#ifndef __USERAUTH_H__
#define __USERAUTH_H__

#include "mesinkata.h"

typedef struct 
{
    char id[3];
    Word email;
    Word password;
}User;

void uRegister();

void uLogin();

void uLogout();

boolean EmailValidRegex(char *regex, Word email);

boolean EmailValidCFG(Word email);

boolean passwordValid(Word password);

void incrementID(char *id);

#endif

