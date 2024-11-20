#include "prioqueue.h"
#include <stdio.h>

void CreatePrioQueue(PrioQueue *pq){
    IDX_HEAD(*pq) = IDX_UNDEF;
    IDX_TAIL(*pq) = IDX_UNDEF;
};

boolean isEmpty(PrioQueue q) {
    return IDX_HEAD(q) == IDX_UNDEF;
};

boolean isFull(PrioQueue q) {
    return (IDX_TAIL(q) + 1) % CAPACITY == IDX_HEAD(q);
};

int length(PrioQueue pq){
    if (isEmpty(pq)) {
        return 0;
    } else {
        return (IDX_TAIL(pq) - IDX_HEAD(pq) + CAPACITY) % CAPACITY + 1;
    }
};

void enqueue(PrioQueue *pq, ElType val){
    

    if (isEmpty(*pq)) {
        IDX_HEAD(*pq) = 0;
    }
    IDX_TAIL(*pq) = (IDX_TAIL(*pq) + 1) % CAPACITY;
    TAIL(*pq) = val;
    
    int i = IDX_TAIL(*pq);
    while (i != IDX_HEAD(*pq)){
        i = (i + CAPACITY) % CAPACITY;
        int ilast = (i - 1 + CAPACITY) % CAPACITY;
        if (pq->buffer[i] > pq->buffer[ilast]){
            // printf("%d, %d\n",pq->buffer[i], pq->buffer[i-1]);
            int swap = pq->buffer[ilast];
            pq->buffer[ilast] = pq->buffer[i];
            pq->buffer[i] = swap; 
        }
        else if (pq->buffer[i] < pq->buffer[ilast]){
            break;
        }
        i--;
    }
};

void dequeue(PrioQueue *pq, ElType *val){
    *val = HEAD(*pq);
    if (IDX_HEAD(*pq) == IDX_TAIL(*pq)) {
        IDX_HEAD(*pq) = IDX_UNDEF;
        IDX_TAIL(*pq) = IDX_UNDEF;
    } else {
        IDX_HEAD(*pq) = (IDX_HEAD(*pq) + 1) % CAPACITY;
    }
};

void displayPrioQueue(PrioQueue pq){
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
};
