#include "user.h"

void createEmptyUser(User *user){
    cpyStringToWord("0", &user->id, false);
    cpyStringToWord("", &user->email, false);
    cpyStringToWord("", &user->password, false);
};

void copyUser(User *user1, User *user2){
    cpyStringToWord(user2->id.TabWord, &user1->id, true);
    cpyStringToWord(user2->email.TabWord, &user1->email, true);
    cpyStringToWord(user2->password.TabWord, &user1->password, true);
};

boolean isUserEqual(User user1, User user2){
    if (strcomp(user1.id.TabWord, user2.id.TabWord, user1.id.Length) && 
    strcomp(user1.email.TabWord, user2.email.TabWord, user1.email.Length) && 
    strcomp(user1.password.TabWord, user2.password.TabWord, user1.password.Length)){
        return true;
    }
    return false;
};

User getUserByID(User *user_data, int n_user, int id){
    User user;
    // int num;
    createEmptyUser(&user);
    for (int i = 0; i < n_user; i++){
        if (charToInt(user_data[i].id.TabWord) == id){
            return user_data[i];
        }
    }
    return user;
};