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
    int num;
    createEmptyUser(&user);
    for (int i = 0; i < n_user; i++){
        if (charToInt(user_data[i].id.TabWord) == id){
            return user_data[i];
        }
    }
    return user;
};

int getIDByEmail(ListStatik daftar_user, int n_user, Word email){
    int i = 0;
    while(i<n_user){

        if(strcomp(daftar_user.contents[i].email.TabWord, email.TabWord, email.Length)){
            return charToInt(daftar_user.contents[i].id.TabWord);
        }

        i+=1;
    }
    return -1;
}

Word getEmailByID(ListStatik daftar_user, int n_user, int id){
    int i = 0;
    while(i<n_user){

        if(charToInt(daftar_user.contents[i].id.TabWord) == id) return daftar_user.contents[i].email;

        i+=1;
    }
    Word a;
    a.TabWord = '';
    a.Length = 0;
    return a;
}