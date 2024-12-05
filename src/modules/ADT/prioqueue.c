#include "prioqueue.h"
#include <stdio.h>

void CreatePrioQueue(PrioQueue *pq){
    IDX_HEAD(*pq) = IDX_UNDEF;
    IDX_TAIL(*pq) = IDX_UNDEF;
};

boolean isEmptyPQ(PrioQueue q) {
    return IDX_HEAD(q) == IDX_UNDEF;
};

boolean isFullPQ(PrioQueue q) {
    return (IDX_TAIL(q) + 1) % CAPACITY == IDX_HEAD(q);
};

int lengthPQ(PrioQueue pq){
    if (isEmptyPQ(pq)) {
        return 0;
    } else {
        return (IDX_TAIL(pq) - IDX_HEAD(pq) + CAPACITY) % CAPACITY + 1;
    }
};

void enqueueAscPQ(PrioQueue *pq, ElType newEmail){
    DraftEmail copy;

    createEmptyDraftEmail(&copy);

    if (isEmptyPQ(*pq)) {
        IDX_HEAD(*pq) = 0;
    }
    IDX_TAIL(*pq) = (IDX_TAIL(*pq) + 1) % CAPACITY;
    TAIL(*pq) = newEmail;
    
    int i = IDX_TAIL(*pq);
    while (i != IDX_HEAD(*pq)){
        i = (i + CAPACITY) % CAPACITY;
        int ilast = (i - 1 + CAPACITY) % CAPACITY;
        if (!isEarlierThan(pq->buffer[i].timestamp,pq->buffer[ilast].timestamp)){
            copyDraftEmail(&copy,&pq->buffer[i]);
            copyDraftEmail(&pq->buffer[i],&pq->buffer[ilast]);
            copyDraftEmail(&pq->buffer[ilast],&copy);
        }
        else {
            break;
        }
        i--;
    }
};

void enqueueDescPQ(PrioQueue *pq, ElType newEmail){
    DraftEmail copy;

    createEmptyDraftEmail(&copy);

    if (isEmptyPQ(*pq)) {
        IDX_HEAD(*pq) = 0;
    }
    IDX_TAIL(*pq) = (IDX_TAIL(*pq) + 1) % CAPACITY;
    TAIL(*pq) = newEmail;
    
    int i = IDX_TAIL(*pq);
    while (i != IDX_HEAD(*pq)){
        i = (i + CAPACITY) % CAPACITY;
        int ilast = (i - 1 + CAPACITY) % CAPACITY;
        if (!isEarlierThan(pq->buffer[i].timestamp,pq->buffer[ilast].timestamp)){
            copyDraftEmail(&copy,&pq->buffer[i]);
            copyDraftEmail(&pq->buffer[i],&pq->buffer[ilast]);
            copyDraftEmail(&pq->buffer[ilast],&copy);
        }
        else {
            break;
        }
        i--;
    }
};

void enqueueDesc(PrioQueue *pq, ElType newEmail){
    DraftEmail copy;

    createEmptyDraftEmail(&copy);

    if (isEmpty(*pq)) {
        IDX_HEAD(*pq) = 0;
    }
    IDX_TAIL(*pq) = (IDX_TAIL(*pq) + 1) % CAPACITY;
    TAIL(*pq) = newEmail;
    
    int i = IDX_TAIL(*pq);
    while (i != IDX_HEAD(*pq)){
        i = (i + CAPACITY) % CAPACITY;
        int ilast = (i - 1 + CAPACITY) % CAPACITY;
        if (isEarlierThan(pq->buffer[i].timestamp,pq->buffer[ilast].timestamp)){
            copyDraftEmail(&copy,&pq->buffer[i]);
            copyDraftEmail(&pq->buffer[i],&pq->buffer[ilast]);
            copyDraftEmail(&pq->buffer[ilast],&copy);
        }
        else {
            break;
        }
        i--;
    }
};

void dequeuePQ(PrioQueue *pq, ElType *newEmail){
    *newEmail = HEAD(*pq);
    if (IDX_HEAD(*pq) == IDX_TAIL(*pq)) {
        IDX_HEAD(*pq) = IDX_UNDEF;
        IDX_TAIL(*pq) = IDX_UNDEF;
    } else {
        IDX_HEAD(*pq) = (IDX_HEAD(*pq) + 1) % CAPACITY;
    }
};

/*void displayPrioQueue(PrioQueue pq){
    if (isEmpty(pq)) {
        printf("[]\n");
    } else {

        int i = IDX_HEAD(pq);
        printf("[");
        do {
            printf("%d", pq.buffer[i]);
            i = (i + 1) % CAPACITY;
            if (i != (IDX_TAIL(pq) + 1) % CAPACITY) {
                printf(",");
            }
        } while (i != (IDX_TAIL(pq) + 1) % CAPACITY);
        printf("]\n");
    }
};*/
