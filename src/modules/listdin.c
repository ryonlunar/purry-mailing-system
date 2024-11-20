#include "listdin.h"
#include <stdio.h>
#include <stdlib.h>

void CreateListDin(ListDin *l, int capacity)
{
    BUFFER(*l) = (ElType *) calloc(capacity,sizeof(ElType));
    CAPACITY(*l) = capacity;
    NEFF(*l) = 0;
}

void dealocateList(ListDin *l)
{
    free(l);
    BUFFER(*l)= NULL;
    CAPACITY(*l) = 0;
    NEFF(*l) = 0;
}

int listLength(ListDin l)
{
    return NEFF(l);
}

IdxType getFirstIdx(ListDin l)
{
    return 0;
}

IdxType getLastIdx(ListDin l)
{
    return NEFF(l) - 1;
}

boolean isIdxValid(ListDin l, IdxType i)
{
    return (i >= 0 && i < CAPACITY(l));
}

boolean isIdxEff(ListDin l, IdxType i)
{
    return (i >= 0 && i < NEFF(l));
}

boolean isEmpty(ListDin l)
{
    return(NEFF(l) == 0);
};

boolean isFull(ListDin l){
    return(NEFF(l) == CAPACITY(l));
};

void readList(ListDin *l){
    int N = -1;

    while (N < 0 || N > CAPACITY(*l)){
        scanf("%d", &N);
    }

    for (int i = 0; i < N; i++){
        scanf("%d", &ELMT(*l, i));
    }

    NEFF(*l) = N;

};

void printList(ListDin l)
{
    if (NEFF(l) == 0){
        printf("[]");
    }
    else{
        printf("[");
        for (int i = 0; i < NEFF(l); i++){
            printf("%d", ELMT(l, i));
            if (i != NEFF(l) - 1){
                printf(",");
            }
        }
        printf("]");
    }

};

ListDin plusMinusList(ListDin l1, ListDin l2, boolean plus)
{
    ListDin l3;
    CreateListDin(&l3, CAPACITY(l1));
    NEFF(l3) = NEFF(l1);

    if (plus){
        for (int i = 0; i < NEFF(l1); i++){
            ELMT(l3, i) = ELMT(l2, i) + ELMT(l1, i);
        }
    }
    else{
        for (int i = 0; i < NEFF(l1); i++){
            ELMT(l3, i) = ELMT(l1, i) - ELMT(l2, i);
        }
    }

    return l3;
};

boolean isListEqual(ListDin l1, ListDin l2){
    if (NEFF(l1) == NEFF(l2)){
        for (int i = 0; i < NEFF(l1); i++){
            if (ELMT(l1,i) != ELMT(l2,i)){
                return false;
            }
        }
        return true;
    }
    else{
        return false;
    }
};

IdxType indexOf(ListDin l, ElType val){
    if (NEFF(l) == 0){
        return IDX_UNDEF;
    }
    else{
        for (IdxType i = 0; i < NEFF(l); i++){
            if (ELMT(l, i) == val){
                return i;
            }
        }
        return IDX_UNDEF;
    }
};

void extremeValues(ListDin l, ElType *max, ElType *min){
    *max = ELMT(l,0);
    *min = ELMT(l,0);

    for (int i = 0; i < NEFF(l); i++){
        if (ELMT(l, i) > *max){
            *max = ELMT(l, i);
        }
        if (ELMT(l, i) < *min){
            *min = ELMT(l, i);
        }
    }
};

void copyList(ListDin lIn, ListDin *lOut){
    CreateListDin(lOut, CAPACITY(lIn));
    CAPACITY(*lOut) = CAPACITY(lIn);
    NEFF(*lOut) = NEFF(lIn);

    for (int i = 0; i < NEFF(lIn); i++){
        ELMT(*lOut, i) = ELMT(lIn, i);
    }
};

ElType sumList(ListDin l){
    ElType sum = 0;

    for (int i = 0; i < NEFF(l); i++){
        sum += ELMT(l, i);
    }

    return sum;
};

int countVal(ListDin l, ElType val){
    int count = 0;

    for (int i = 0; i < NEFF(l); i++){
        if(ELMT(l,i) == val){
            count++;
        }
    }

    return count;
};

void sort(ListDin *l, boolean asc){
    ElType temp;
    if (asc){
        for (int i = 0; i < listLength(*l); i++){
            for (int j = i + 1; j < NEFF(*l); j++){
                if (ELMT(*l, i) > ELMT(*l, j)){
                    temp = ELMT(*l, i);
                    ELMT(*l, i) = ELMT(*l, j);
                    ELMT(*l, j) = temp;
                }
            }
        }
    }
    else{
        for (int i = 0; i < listLength(*l); i++){
            for (int j = i + 1; j < NEFF(*l); j++){
                if (ELMT(*l, i) < ELMT(*l, j)){
                    temp = ELMT(*l, i);
                    ELMT(*l, i) = ELMT(*l, j);
                    ELMT(*l, j) = temp;
                }
            }
        }
    }
};

void insertLast(ListDin *l, ElType val){
    // BUFFER(*l) = realloc(BUFFER(*l), (CAPACITY(*l) + 1) * sizeof(ElType));
    ELMT(*l, getLastIdx(*l)+1) = val;
    NEFF(*l)++;
};

void deleteLast(ListDin *l, ElType *val){
    *val = ELMT(*l, getLastIdx(*l));
    ELMT(*l, getLastIdx(*l)) = 0;
    // BUFFER(*l) = realloc(BUFFER(*l), (CAPACITY(*l) - 1) * sizeof(ElType));
    NEFF(*l)--;
};

void expandList(ListDin *l, int num){
    BUFFER(*l) = realloc(BUFFER(*l), (CAPACITY(*l) + num) * sizeof(ElType));
    CAPACITY(*l) += num;
};

void shrinkList(ListDin *l, int num){
    BUFFER(*l) = realloc(BUFFER(*l), (CAPACITY(*l) - num) * sizeof(ElType));
    CAPACITY(*l) -= num;
};

void compressList(ListDin *l){
    BUFFER(*l) = realloc(BUFFER(*l), NEFF(*l) * sizeof(ElType));
    CAPACITY(*l) = NEFF(*l);
};
