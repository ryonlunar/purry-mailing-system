#ifndef __USER_H_
#define __USER_H_

#include "mesinkata.h"
#include "listuserstatik.h"
#include "mesinkatafile.h"
#include "boolean.h"
#include "mesinkarakterfile.h"

typedef struct
{
    Word id;
    Word email;
    Word password;
}User;

void createEmptyUser(User *user);

void copyUser(User *user1, User *user2);
/* Copy user2 to user1 */

boolean isUserEqual(User user1, User user2);

User getUserByID(User *user_data, int n_user, int id);

int getIDByEmail(ListStatik daftar_user, int n_user, Word email);

Word getEmailByID(ListStatik daftar_user, int n_user, int id);

#endif