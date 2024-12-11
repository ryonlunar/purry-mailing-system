#include "prioqueue.h"

void CreatePrioQueue(PrioQueue *pq){
    IDX_HEAD_PQ(*pq) = IDX_UNDEF;
    IDX_TAIL_PQ(*pq) = IDX_UNDEF;
};

boolean isEmptyPQ(PrioQueue q) {
    return IDX_HEAD_PQ(q) == IDX_UNDEF;
};

boolean isFullPQ(PrioQueue q) {
    return (IDX_TAIL_PQ(q) + 1) % CAPACITY_PQ == IDX_HEAD_PQ(q);
};

int lengthPQ(PrioQueue pq){
    if (isEmptyPQ(pq)) {
        return 0;
    } else {
        return (IDX_TAIL_PQ(pq) - IDX_HEAD_PQ(pq) + CAPACITY_PQ) % CAPACITY_PQ + 1;
    }
};

void enqueueAscPQ(PrioQueue *pq, DraftEmail newEmail){
    DraftEmail copy;
    createEmptyDraftEmail(&copy);

    if (isEmptyPQ(*pq)) {
        IDX_HEAD_PQ(*pq) = 0;
    }
    IDX_TAIL_PQ(*pq) = (IDX_TAIL_PQ(*pq) + 1) % CAPACITY_PQ;
    TAIL_PQ(*pq) = newEmail;
    
    int i = IDX_TAIL_PQ(*pq);
    while (i != IDX_HEAD_PQ(*pq)){
        i = (i + CAPACITY_PQ) % CAPACITY_PQ;
        int ilast = (i - 1 + CAPACITY_PQ) % CAPACITY_PQ;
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

void enqueueDescPQ(PrioQueue *pq, DraftEmail newEmail){
    DraftEmail copy;

    createEmptyDraftEmail(&copy);

    if (isEmptyPQ(*pq)) {
        IDX_HEAD_PQ(*pq) = 0;
    }
    IDX_TAIL_PQ(*pq) = (IDX_TAIL_PQ(*pq) + 1) % CAPACITY_PQ;
    TAIL_PQ(*pq) = newEmail;
    
    int i = IDX_TAIL_PQ(*pq);
    while (i != IDX_HEAD_PQ(*pq)){
        i = (i + CAPACITY_PQ) % CAPACITY_PQ;
        int ilast = (i - 1 + CAPACITY_PQ) % CAPACITY_PQ;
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

void dequeuePQ(PrioQueue *pq, DraftEmail *newEmail){
    *newEmail = HEAD_PQ(*pq);
    if (IDX_HEAD_PQ(*pq) == IDX_TAIL_PQ(*pq)) {
        IDX_HEAD_PQ(*pq) = IDX_UNDEF;
        IDX_TAIL_PQ(*pq) = IDX_UNDEF;
    } else {
        IDX_HEAD_PQ(*pq) = (IDX_HEAD_PQ(*pq) + 1) % CAPACITY_PQ;
    }
};

void displayPrioQueue(PrioQueue pq){
    if (isEmptyPQ(pq)) {
        printf("[]\n");
    } else {

        int i = IDX_HEAD_PQ(pq);
        printf("[");
        do {
            // printf("%d", pq.buffer[i]);
            printDraftEmail(pq.buffer[i]);
            i = (i + 1) % CAPACITY_PQ;
            if (i != (IDX_TAIL_PQ(pq) + 1) % CAPACITY_PQ) {
                printf(",");
            }
        } while (i != (IDX_TAIL_PQ(pq) + 1) % CAPACITY_PQ);
        printf("]\n");
    }
};
