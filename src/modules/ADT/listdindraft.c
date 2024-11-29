#include "draftemail.h"
#include "listdindraft.h"
#include <stdio.h>
#include <stdlib.h>

void CreateListDin(ListDin *l, int capacity)
{
    BUFFERDin(*l) = (DraftEmail *) calloc(capacity,sizeof(DraftEmail));
    CAPACITYDin(*l) = capacity;
    NEFFDin(*l) = 0;
}

void dealocateListDin(ListDin *l)
{
    free(l);
    BUFFERDin(*l)= NULL;
    CAPACITYDin(*l) = 0;
    NEFFDin(*l) = 0;
}

int listLengthDin(ListDin l)
{
    return NEFFDin(l);
}

IdxType getFirstIdxDin(ListDin l)
{
    return 0;
}

IdxType getLastIdxDin(ListDin l)
{
    return NEFFDin(l) - 1;
}

boolean isIdxValidDin(ListDin l, IdxType i)
{
    return (i >= 0 && i < CAPACITYDin(l));
}

boolean isIdxEffDin(ListDin l, IdxType i)
{
    return (i >= 0 && i < NEFFDin(l));
}

boolean isEmptyDin(ListDin l)
{
    return(NEFFDin(l) == 0);
};

boolean isFullDin(ListDin l){
    return(NEFFDin(l) == CAPACITYDin(l));
};

void insertAtDin(ListDin *l, int idx, DraftEmail val) {
    if (NEFFDin(*l) >= CAPACITYDin(*l)) {
        expandListDin(l, 20);
    }
    if (idx < 0 || idx > NEFFDin(*l)) {
        printf("Invalid index.\n");
        return;
    }
    for (int i = NEFFDin(*l); i > idx; i--) {
        ELMTDin(*l, i) = ELMTDin(*l, i - 1);
    }
    ELMTDin(*l, idx) = val;
    NEFFDin(*l)++;
}

void deleteAtDin(ListDin *l, int idx) {
    if (idx < 0 || idx >= NEFFDin(*l)) {
        printf("Invalid index.\n");
        return;
    }
    for (int i = idx; i < NEFFDin(*l) - 1; i++) {
        ELMTDin(*l, i) = ELMTDin(*l, i + 1);
    }
    NEFFDin(*l)--;
}

void insertLastDin(ListDin *l, DraftEmail val) {
    // printf("NEFF: %d\n", NEFFDin(*l));
    if (NEFFDin(*l) >= CAPACITYDin(*l) / 2) {
        BUFFERDin(*l) = realloc(BUFFERDin(*l), (CAPACITYDin(*l) * 2) * sizeof(DraftEmail));
        if (BUFFERDin(*l) == NULL) {
            printf("Memory allocation failed\n");
            return;
        }
        CAPACITYDin(*l) *= 2;
    }
    ELMTDin(*l, getLastIdxDin(*l) + 1) = val;
    NEFFDin(*l)++;
}

void deleteLastDin(ListDin *l, DraftEmail *val){
    *val = ELMTDin(*l, getLastIdxDin(*l));
    NEFFDin(*l)--;
};

void expandListDin(ListDin *l, int num){
    BUFFERDin(*l) = realloc(BUFFERDin(*l), (CAPACITYDin(*l) + num) * sizeof(DraftEmail));
    CAPACITYDin(*l) += num;
};

void shrinkListDin(ListDin *l, int num){
    BUFFERDin(*l) = realloc(BUFFERDin(*l), (CAPACITYDin(*l) - num) * sizeof(DraftEmail));
    CAPACITYDin(*l) -= num;
};

void compressListDin(ListDin *l){
    BUFFERDin(*l) = realloc(BUFFERDin(*l), NEFFDin(*l) * sizeof(DraftEmail));
    CAPACITYDin(*l) = NEFFDin(*l);
};

// int main(){
//     DraftEmail draft_email;
//     ListDin draft_email_data;

//     CreateListDin(&draft_email_data, 100);
//     draft_email.email_id = 1;
//     draft_email.sender_id = 1;
//     draft_email.receiver_id = 2;
//     draft_email.cc_id = 3;
//     draft_email.timestamp.year = 2021;
//     draft_email.timestamp.month = 10;
//     draft_email.timestamp.day = 10;
//     draft_email.timestamp.hour = 10;
//     draft_email.timestamp.minute = 10;
//     draft_email.subject = "Hello";
//     draft_email.body = "Hello World";
//     draft_email.reply_to = 0;
//     draft_email.status = true;
//     // printDraftEmail(draft_email);

//     insertLastDin(&draft_email_data, draft_email);
//     printDraftEmail(draft_email_data.buffer[0]);
// }
