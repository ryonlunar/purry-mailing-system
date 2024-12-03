#include "queue.h"
#include "stdio.h"

void CreateQueue(Queue *q) {
    IDX_HEAD(*q) = IDX_UNDEF;
    IDX_TAIL(*q) = IDX_UNDEF;
}

boolean isEmpty(Queue q) {
    return IDX_HEAD(q) == IDX_UNDEF;
}

boolean isFull(Queue q) {
    return (IDX_TAIL(q) + 1) % CAPACITY == IDX_HEAD(q);
}

int length(Queue q) {
    if (isEmpty(q)) {
        return 0;
    } else {
        return (IDX_TAIL(q) - IDX_HEAD(q) + CAPACITY) % CAPACITY + 1;
    }
}

void enqueue(Queue *q, ElType val) {
    if (!isFull(*q)) {
        if (isEmpty(*q)) {
            IDX_HEAD(*q) = 0;
        }
        IDX_TAIL(*q) = (IDX_TAIL(*q) + 1) % CAPACITY;
        TAIL(*q) = val;
    }
}

void dequeue(Queue *q, ElType *val) {
    *val = HEAD(*q);
    if (IDX_HEAD(*q) == IDX_TAIL(*q)) {
        IDX_HEAD(*q) = IDX_UNDEF;
        IDX_TAIL(*q) = IDX_UNDEF;
    } else {
        IDX_HEAD(*q) = (IDX_HEAD(*q) + 1) % CAPACITY;
    }
}

void displayQueue(Queue q) {
    if (isEmpty(q)) {
        printf("[]\n");
    } else {
        int i = IDX_HEAD(q);
        printf("[");
        do {
            printf("%d", q.buffer[i]);
            i = (i + 1) % CAPACITY;
            if (i != (IDX_TAIL(q) + 1) % CAPACITY) {
                printf(",");
            }
        } while (i != (IDX_TAIL(q) + 1) % CAPACITY);
        printf("]\n");
    }
}