#include "user.h"

void createEmptyUser(User *user){
    cpyStringToWord("0", &user->id, false);
    cpyStringToWord("", &user->email, false);
    cpyStringToWord("", &user->password, false);
};