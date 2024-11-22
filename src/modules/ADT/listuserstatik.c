#include "listuserstatik.h"
#include <stdio.h>


void CreateListStatik(ListStatik *l)
{
    for (int i = 0; i < CAPACITY; i++)
    {
        // copyUser(&ELMT(*l, i), MARK);
        ELMT(*l, i) = MARK;
    }
}

int listLength(ListStatik l)
{
    // while(1){

    // }
    int count = 0;
    for (int i = 0; i < CAPACITY; i++)
    {
        if (!isUserEqual(ELMT(l, i), MARK))
        {
            count++;
        }
        if (isUserEqual(ELMT(l, i), MARK))
        {
            break;
        }
    }
    return count;
}

IdxType getFirstIdx(ListStatik l)
{
    for (int i = 0; i < CAPACITY; i++)
    {
        if (!isUserEqual(ELMT(l, i), MARK))
        {
            return i;
        }
    }
}

IdxType getLastIdx(ListStatik l)
{
    return (listLength(l) - 1);
};

boolean isIdxValid(ListStatik l, IdxType i)
{
    if (i >= IDX_MIN && i < CAPACITY)
    {
        return true;
    }
    else
    {
        return false;
    }
}

boolean isIdxEff(ListStatik l, IdxType i)
{
    // while(1){

    // }
    if (i >= IDX_MIN && i <= getLastIdx(l))
    {
        return true;
    }
    else
    {
        return false;
    }
}

boolean isEmpty(ListStatik l)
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

boolean isFull(ListStatik l)
{
    
    if (listLength(l) == CAPACITY)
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
    
//     while (n < 0 || n > CAPACITY)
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
//         ELMT(*l, i) = user;
//     }
// }

void printList(ListStatik l)
{
    printf("[\n");

    for (int i = 0; i < listLength(l); i++)
    {
        if (i == listLength(l) - 1)
        {
            printf("    [%s\n    %s\n    %s]\n", ELMT(l, i).id.TabWord, ELMT(l, i).email.TabWord, ELMT(l, i).password.TabWord);
            break;
        }
        printf("    [%s\n    %s\n    %s]\n,", ELMT(l, i).id.TabWord, ELMT(l, i).email.TabWord, ELMT(l, i).password.TabWord);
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
        if (!isUserEqual(ELMT(l1, i), ELMT(l2, i)))
        {
            return false;
        }
    }

    return true;

}

int indexOf(ListStatik l, ElType val)
{
    for (int i = 0; i < listLength(l); i++)
    {
        if (isUserEqual(ELMT(l, i), val))
        {
            return i;
        }
    }

    return IDX_UNDEF;
}

void insertFirst(ListStatik *l, ElType val)
{

    if (isEmpty(*l))
    {
        ELMT(*l, 0) = val;
    }
    else
    {
        for (int i = listLength(*l); i >= 0; i--)
        {
            ELMT(*l, i + 1) = ELMT(*l, i);
        }
        ELMT(*l, 0) = val;
    }
}

void insertAt(ListStatik *l, ElType val, IdxType idx)
{   

    int i;

    for (int i = listLength(*l); i > idx; i--)
    {
        ELMT(*l, i) = ELMT(*l, i-1);
    }

    ELMT(*l, idx)  = val;
}

void insertLast(ListStatik *l, ElType val)
{

    ELMT(*l, listLength(*l)) = val;
}

void deleteFirst(ListStatik *l, ElType *val)
{

    *val = ELMT(*l,0);

    for(int i = 0; i < listLength(*l); i++)
    {
        ELMT(*l, i) = ELMT(*l, i + 1);
    }
}

void deleteAt(ListStatik *l, ElType *val, IdxType idx)
{

    *val = ELMT(*l,idx);

    for(int i = idx; i < listLength(*l); i++)
    {
        ELMT(*l, i) = ELMT(*l, i + 1);
    }
}

void deleteLast(ListStatik *l, ElType *val)
{   

    *val = ELMT(*l, listLength(*l) - 1);

    ELMT(*l, listLength(*l) - 1) = MARK;
}