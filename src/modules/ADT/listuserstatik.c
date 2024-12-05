#include "listuserstatik.h"
#include <stdio.h>
ListStatik user_data;

// how to run: gcc listuserstatik.c user.c mesinkatafile.c mesinkarakterfile.c datetime.c mesinkata.c mesinkarakter.c

void CreateListStatik(ListStatik *l)
{
    for (int i = 0; i < USER_CAPACITY; i++)
    {
        // copyUser(&ELMT_LUS(*l, i), MARK_USER);
        ELMT_LUS(*l, i) = MARK_USER;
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
            printf("    [%s\n    %s\n    %s]\n", ELMT_LUS(l, i).id.TabWord, ELMT_LUS(l, i).email.TabWord, ELMT_LUS(l, i).password.TabWord);
            break;
        }
        printf("    [%s\n    %s\n    %s]\n,", ELMT_LUS(l, i).id.TabWord, ELMT_LUS(l, i).email.TabWord, ELMT_LUS(l, i).password.TabWord);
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
        ELMT_LUS(*l, 0) = val;
    }
    else
    {
        for (int i = listLength(*l); i >= 0; i--)
        {
            ELMT_LUS(*l, i + 1) = ELMT_LUS(*l, i);
        }
        ELMT_LUS(*l, 0) = val;
    }
}

void insertAtLS(ListStatik *l, User val, IdxType idx)
{   

    for (int i = listLength(*l); i > idx; i--)
    {
        ELMT_LUS(*l, i) = ELMT_LUS(*l, i-1);
    }

    ELMT_LUS(*l, idx)  = val;
}

void insertLastLS(ListStatik *l, User val)
{
    printf("listLength: %d\n", listLength(*l));
    ELMT_LUS(*l, listLength(*l)) = val;
}

void deleteFirstLS(ListStatik *l, User *val)
{

    *val = ELMT_LUS(*l,0);

    for(int i = 0; i < listLength(*l); i++)
    {
        ELMT_LUS(*l, i) = ELMT_LUS(*l, i + 1);
    }
}

void deleteAtLS(ListStatik *l, User *val, IdxType idx)
{

    *val = ELMT_LUS(*l,idx);

    for(int i = idx; i < listLength(*l); i++)
    {
        ELMT_LUS(*l, i) = ELMT_LUS(*l, i + 1);
    }
}

void deleteLastLS(ListStatik *l, User *val)
{   

    *val = ELMT_LUS(*l, listLength(*l) - 1);

    ELMT_LUS(*l, listLength(*l) - 1) = MARK_USER;
}

void readUserCFG(ListStatik *user_data, int *n_user, char * path){
    char user_path[255];
    snprintf(user_path, sizeof(user_path), "%s/%s", path, "pengguna.config");
    // printf("%s\n", user_path);
    STARTWORDFILE(user_path);
    *n_user = wordToIntFILE(currentWordFILE);
    // printWordFILE(currentWordFILE);printf("\n");
    ADVWORDFILE();
    for(int i = 0; i < *n_user; i++){
        User new_user;
        createEmptyUser(&new_user);
        
        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&new_user.id, &currentWordFILE);
        // printf("id: %s\n", new_user.id.TabWord);
        // printf("%d\n", new_user.id);
        // printWordFILE(new_user.id);printf("\n");
        ADVWORDFILE();

        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&new_user.email, &currentWordFILE);
        // printf("email: %s\n", new_user.email.TabWord);
        // printWordFILE(new_user.email);printf("\n");
        ADVWORDFILE();

        // printWordFILE(currentWordFILE);printf("\n");
        copyWordwWordFILE(&new_user.password, &currentWordFILE);
        // printf("password: %s\n", new_user.password.TabWord);
        // printWordFILE(new_user.password);printf("\n");
        ADVWORDFILE();

        
        insertAtLS(user_data, new_user, i);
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