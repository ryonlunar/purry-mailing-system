#ifndef __USER_H_
#define __USER_H_

#include "mesinkata.h"

typedef struct 
{
    Word id;
    Word email;
    Word password;
}User;

void createEmptyUser(User *user);

#endif