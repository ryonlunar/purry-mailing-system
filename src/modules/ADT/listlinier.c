#include "listlinier.h"
#include <stdio.h>
#include <stdlib.h>

Address newNode(ElType val){
    Address p = (Address) malloc(sizeof(Node));
    if (p != NULL){
        INFO(p) = val;
        NEXT(p) = NULL;
    }
    return p;
};

void CreateList(List *l)
{
    FIRST(*l) = NULL;
}

boolean isEmptyLL(List l)
{
    return FIRST(l) == NULL;
}

ElType getElmtLL(List l, int idx)
{
    Address p = FIRST(l);
    int i = 0;
    while (i < idx)
    {
        p = NEXT(p);
        i++;
    }
    return INFO(p);
}

void setElmtLL(List *l, int idx, ElType val)
{
    Address p = FIRST(*l);
    int i = 0;
    while (i < idx)
    {
        p = NEXT(p);
        i++;
    }
    INFO(p) = val;
}

int indexOfLL(List l, ElType val)
{
    Address p = FIRST(l);
    int i = 0;
    while (p != NULL)
    {
        if (INFO(p) == val)
        {
            return i;
        }
        p = NEXT(p);
        i++;
    }
    return IDX_UNDEF;
}

void insertFirst(List *l, ElType val)
{
    Address p = newNode(val);
    if (p != NULL)
    {
        NEXT(p) = FIRST(*l);
        FIRST(*l) = p;
    }
}

void insertAfter(List *l, Address *p, ElType val)
{
    Address newP = newNode(val);
    if (newP != NULL)
    {
        NEXT(newP) = NEXT(*p);
        NEXT(*p) = newP;
    }
}

void insertLast(List *l, ElType val)
{
    Address p = FIRST(*l);
    if (p == NULL)
    {
        insertFirst(l, val);
    }
    else
    {
        while (NEXT(p) != NULL)
        {
            p = NEXT(p);
        }
        insertAfter(l, &p, val);
    }
}

void insertAt(List *l, ElType val, int idx) {

    if (idx == 0) {
        insertFirst(l, val);
    } 

    else if (idx > 0 && idx <= lengthLL(*l)) {
        Address p = FIRST(*l);
        int i = 0;

        while (i < idx - 1 && p != NULL) {
            p = NEXT(p);
            i++;
        }

        if (p != NULL) {
            insertAfter(l, &p, val);
        }
    }
}


void deleteFirst(List *l, ElType *val)
{
    Address p = FIRST(*l);
    *val = INFO(p);
    FIRST(*l) = NEXT(p);
    free(p);
}

void deleteAfter(List *l, Address *p, ElType *val)
{
    Address q = NEXT(*p);
    *val = INFO(q);
    NEXT(*p) = NEXT(q);
    free(q);
}

void deleteLast(List *l, ElType *val)
{
    Address p = FIRST(*l);
    if (NEXT(p) == NULL)
    {
        deleteFirst(l, val);
    }
    else
    {
        while (NEXT(NEXT(p)) != NULL)
        {
            p = NEXT(p);
        }
        deleteAfter(l, &p, val);
    }
}

void deleteAt(List *l, int idx, ElType *val) {
    if (idx == 0) {
        deleteFirst(l, val);
    } else if (idx > 0 && idx < lengthLL(*l)) {
        Address p = FIRST(*l);
        int i = 0;
        while (i < idx - 1 && p != NULL) {
            p = NEXT(p);
            i++;
        }
        if (p != NULL && NEXT(p) != NULL) {
            deleteAfter(l, &p, val);
        }
    }
}


void displayList(List l) {

    Address p = FIRST(l);

    printf("[");

    while (p != NULL) {
        printf("%d", INFO(p));
        p = NEXT(p);

        if (p != NULL) {
            printf(",");
        }
    }

    printf("]");
}

int lengthLL(List l) {

    Address p = FIRST(l);
    int count = 0;

    while (p != NULL) {
        count++;
        p = NEXT(p);
    }

    return count;
}

List concat(List l1, List l2) {

    List l3;
    CreateList(&l3);

    Address p = FIRST(l1);

    while (p != NULL) {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }

    p = FIRST(l2);

    while (p != NULL) {
        insertLast(&l3, INFO(p));
        p = NEXT(p);
    }

    return l3;
}



