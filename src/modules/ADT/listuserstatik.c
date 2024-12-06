#include "listuserstatik.h"
#include <stdio.h>
ListStatik user_data;

// how to run: gcc listuserstatik.c user.c mesinkatafile.c mesinkarakterfile.c datetime.c mesinkata.c mesinkarakter.c

void CreateListStatik(ListStatik *l)
{
    for (int i = 0; i < USER_CAPACITY; i++)
    {
        copyWordwWordFILE(&ELMT_LUS(*l, i).id, &MARK_USER.id);
        copyWordwWordFILE(&ELMT_LUS(*l, i).email, &MARK_USER.email);
        copyWordwWordFILE(&ELMT_LUS(*l, i).password, &MARK_USER.password);
    }
}

int listLength(ListStatik l)
{
    // while(1){

    // }
    int count = 0;
    for (int i = 0; i < USER_CAPACITY; i++)
    {
        if (!isUserEqual(ELMT_LUS(l, i), MARK_USER))
        {
            count++;
        }
        if (isUserEqual(ELMT_LUS(l, i), MARK_USER))
        {
            break;
        }
    }
    return count;
}

IdxType getFirstIdx(ListStatik l)
{
    for (int i = 0; i < USER_CAPACITY; i++)
    {
        if (!isUserEqual(ELMT_LUS(l, i), MARK_USER))
        {
            return i;
        }
    }
    return 0;
}

IdxType getLastIdx(ListStatik l)
{
    return (listLength(l) - 1);
};

boolean isIdxValid(ListStatik l, IdxType i)
{
    if (i >= IDX_MIN_USER && i < USER_CAPACITY)
    {
        return true;
    }
    else
    {
        return false;
    }
}

boolean isIdxEffLS(ListStatik l, IdxType i)
{
    // while(1){

    // }
    if (i >= IDX_MIN_USER && i <= getLastIdx(l))
    {
        return true;
    }
    else
    {
        return false;
    }
}

boolean isEmptyLus(ListStatik l)
{
    
    if (listLength(l) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

boolean isFullLus(ListStatik l)
{
    
    if (listLength(l) == USER_CAPACITY)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// void readList(ListStatik *l)
// {

//     int n,input,i;

//     n = -1; 

//     CreateListStatik(l);
    
//     while (n < 0 || n > USER_CAPACITY)
//     {
//         scanf("%d", &n);
//     }

//     for (int i = 0; i < n; i++)
//     {   
//         User user;
//         Word word_input;
//         createEmptyUser(&user);
//         cpyStringToWord("", &word_input, false);
//         int wordcount = 0;
//         while (wordcount < 3)
//         {
//             cpyStringToWord("", &word_input, false);
//             int j = 0;
//             while (j < 3)
//             {
//                 cpyStringToWord("", &word_input, false);
//                 j++;
//             }
//             wordcount++;
//         }
//         ELMT_LUS(*l, i) = user;
//     }
// }

void printList(ListStatik l)
{
    printf("[\n");

    for (int i = 0; i < listLength(l); i++)
    {
        if (i == listLength(l) - 1)
        {
            printf("    [%s,    %s,    %s]\n", ELMT_LUS(l, i).id.TabWord, ELMT_LUS(l, i).email.TabWord, ELMT_LUS(l, i).password.TabWord);
            break;
        }
        printf("    [%s,    %s,    %s]\n,", ELMT_LUS(l, i).id.TabWord, ELMT_LUS(l, i).email.TabWord, ELMT_LUS(l, i).password.TabWord);
    }

    printf("]");
};


boolean isListEqual(ListStatik l1, ListStatik l2)
{

    if (listLength(l1) != listLength(l2))
    {
        return false;
    }

    for (int i = 0; i < listLength(l1); i++)
    {
        if (!isUserEqual(ELMT_LUS(l1, i), ELMT_LUS(l2, i)))
        {
            return false;
        }
    }

    return true;

}

int indexOfLS(ListStatik l, User val)
{
    for (int i = 0; i < listLength(l); i++)
    {
        if (isUserEqual(ELMT_LUS(l, i), val))
        {
            return i;
        }
    }

    return IDX_UNDEF_USER;
}

void insertFirstLS(ListStatik *l, User val)
{

    if (isEmptyLus(*l))
    {
        copyWordwWordFILE(&ELMT_LUS(*l, 0).id, &val.id);
        copyWordwWordFILE(&ELMT_LUS(*l, 0).email, &val.email);
        copyWordwWordFILE(&ELMT_LUS(*l, 0).password, &val.password);
    }
    else
    {
        for (int i = listLength(*l); i >= 0; i--)
        {
            copyWordwWordFILE(&ELMT_LUS(*l, i).id, &ELMT_LUS(*l, i-1).id);
            copyWordwWordFILE(&ELMT_LUS(*l, i).email, &ELMT_LUS(*l, i-1).email);
            copyWordwWordFILE(&ELMT_LUS(*l, i).password, &ELMT_LUS(*l, i-1).password);
        }
        copyWordwWordFILE(&ELMT_LUS(*l, 0).id, &val.id);
        copyWordwWordFILE(&ELMT_LUS(*l, 0).email, &val.email);
        copyWordwWordFILE(&ELMT_LUS(*l, 0).password, &val.password);
    }
}

void insertAtLS(ListStatik *l, User val, IdxType idx)
{   
    for (int i = listLength(*l); i > idx; i--)
    {
        copyWordwWordFILE(&ELMT_LUS(*l, i).id, &ELMT_LUS(*l, i-1).id);
        copyWordwWordFILE(&ELMT_LUS(*l, i).email, &ELMT_LUS(*l, i-1).email);
        copyWordwWordFILE(&ELMT_LUS(*l, i).password, &ELMT_LUS(*l, i-1).password);
    }

    copyWordwWordFILE(&ELMT_LUS(*l, idx).id, &val.id);
    copyWordwWordFILE(&ELMT_LUS(*l, idx).email, &val.email);
    copyWordwWordFILE(&ELMT_LUS(*l, idx).password, &val.password);
    
}

void insertLastLS(ListStatik *l, User val)
{
    // printf("listLength: %d\n", listLength(*l));
    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l)).id, &val.id);
    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l)).email, &val.email);
    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l)).password, &val.password);
}

void deleteFirstLS(ListStatik *l, User *val)
{
    copyWordwWordFILE(&val->id, &ELMT_LUS(*l, 0).id);
    copyWordwWordFILE(&val->email, &ELMT_LUS(*l, 0).email);
    copyWordwWordFILE(&val->password, &ELMT_LUS(*l, 0).password);

    for(int i = 0; i < listLength(*l); i++)
    {   
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).id, &ELMT_LUS(*l, i+1).id);
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).email, &ELMT_LUS(*l, i+1).email);
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).password, &ELMT_LUS(*l, i+1).password);
    }
}

void deleteAtLS(ListStatik *l, User *val, IdxType idx)
{

    copyWordwWordFILE(&val->id, &ELMT_LUS(*l, idx).id);
    copyWordwWordFILE(&val->email, &ELMT_LUS(*l, idx).email);
    copyWordwWordFILE(&val->password, &ELMT_LUS(*l, idx).password);

    for(int i = idx; i < listLength(*l); i++)
    {
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).id, &ELMT_LUS(*l, i+1).id);
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).email, &ELMT_LUS(*l, i+1).email);
        copyWordwWordFILE(&ELMT_LUS(*l, i+1).password, &ELMT_LUS(*l, i+1).password);
    }
}

void deleteLastLS(ListStatik *l, User *val)
{   

    copyWordwWordFILE(&val->id, &ELMT_LUS(*l, listLength(*l) - 1).id);
    copyWordwWordFILE(&val->email, &ELMT_LUS(*l, listLength(*l) - 1).email);
    copyWordwWordFILE(&val->password, &ELMT_LUS(*l, listLength(*l) - 1).password);

    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l) - 1).id, &MARK_USER.id);
    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l) - 1).email, &MARK_USER.email);
    copyWordwWordFILE(&ELMT_LUS(*l, listLength(*l) - 1).password, &MARK_USER.password);

    // ELMT_LUS(*l, listLength(*l) - 1) = MARK_USER;
}

void readUserCFG(ListStatik *user_data, int *n_user, char * path){
    char user_path[255];
    snprintf(user_path, sizeof(user_path), "%s/%s", path, "pengguna.config");
    // printf("%s\n", user_path);
    STARTWORDFILE(user_path);
    *n_user = wordToIntFILE(currentWordFILE);
    // printWordFILE(currentWordFILE);printf("\n");
    ADVWORDFILE();
    int length = *n_user;
    for(int i = 0; i < length; i++){
        User new_user;
        Word temp_id;
        Word temp_email;
        Word temp_pass;
        
        createEmptyUser(&new_user);
        
        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&temp_id, &currentWordFILE);
        // printWordFILE(new_user.id);printf("\n");
        cpyStringToWord(temp_id.TabWord, &new_user.id, false);
        ADVWORDFILE();
        
        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&temp_email, &currentWordFILE);
        // printWordFILE(new_user.email);printf("\n");
        cpyStringToWord(temp_email.TabWord, &new_user.email, false);
        ADVWORDFILE();

        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&temp_pass, &currentWordFILE);
        // printWordFILE(new_user.password);printf("\n");
        cpyStringToWord(temp_pass.TabWord, &new_user.password, false);
        ADVWORDFILE();
        
        insertAtLS(user_data, new_user, i);
        // printf("%s\n",currentWordFILE.TabWord);
    }
}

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
    cpyStringToWord("", &a, false);
    return a;
}

// int main(){
//     int n_user;
//     readUserCFG(&user_data, &n_user, "../../../config/admin");
//     // printList(user_data);
//     for(int i = 0; i < n_user; i++){
//         // printf("%s\n", user_data.contents[i].id.TabWord);
//         // printf("%s\n", user_data.contents[i].email.TabWord);
//         // printf("%s\n", user_data.contents[i].password.TabWord);
//         // printWordFILE(user_data.contents[i].id);printf("\n");
//         // printWordFILE(user_data.contents[i].email);printf("\n");
//         // printWordFILE(user_data.contents[i].password);printf("\n");
//     }
//     return 0;
// }

User getUserByID(ListStatik user_data, int n_user, int id){
    int i = 0;
    while(i<n_user){
        if(charToInt(user_data.contents[i].id.TabWord) == id){
            return user_data.contents[i];
        }
        i+=1;
    }
    User a;
    createEmptyUser(&a);
    return a;

};