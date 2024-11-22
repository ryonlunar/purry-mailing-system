#include "stack.h"
#include <stdio.h>

void CreateEmpty(Stack *S){
    Top(*S) = Nil;
};

boolean IsEmpty(Stack S){
    return Top(S) == Nil;
};

boolean IsFull(Stack S){
    return Top(S) == MaxEl-1;
};

void Push(Stack *S, infotype X){
    if (!IsFull(*S)){
        Top(*S)++;
        copyDraftEmail(&InfoTop(*S), &X);
    }
};

void Pop(Stack *S, infotype *X){
    if (!IsEmpty(*S)){
        copyDraftEmail(&(*X), &InfoTop(*S));
        Top(*S)--;
    }
};