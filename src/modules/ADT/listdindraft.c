#include "draftemail.h"
#include "listdindraft.h"
#include <stdio.h>
#include <stdlib.h>
ListDin draft_email_data;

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

void readDraftEmailCFG(int *n_draftEmail, ListDin *draft_email_data, char * path){
    char email_path[255];
    snprintf(email_path, sizeof(email_path), "%s/%s", path, "email.config");
    // printf("%s\n", email_path);
    STARTWORDFILE(email_path);
    *n_draftEmail = wordToIntFILE(currentWordFILE);
    ADVWORDFILE();
    for(int i = 0; i < *n_draftEmail; i++){
        DraftEmail new_draft_email;
        createEmptyDraftEmail(&new_draft_email);
        
        new_draft_email.email_id = wordToIntFILE(currentWordFILE);
        // printf("%d\n", new_draft_email.email_id);
        ADVWORDFILE();

        new_draft_email.sender_id = wordToIntFILE(currentWordFILE);
        // printf("%d\n", new_draft_email.sender_id);
        ADVWORDFILE();

        new_draft_email.receiver_id = wordToIntFILE(currentWordFILE);
        // printf("%d\n", new_draft_email.receiver_id);
        ADVWORDFILE();

        new_draft_email.cc_id = wordToIntFILE(currentWordFILE);
        // printf("%d\n", new_draft_email.cc_id);
        ADVWORDFILE();
        // printWordFILE(currentWordFILE);

        // printWordFILE(currentWordFILE);
        new_draft_email.timestamp = wordToDateTimeFILE(currentWordFILE);
        // printDateTime(new_draft_email.timestamp);printf("\n");
        ADVWORDFILE();

        copyWordwWordFILE(&new_draft_email.subject, &currentWordFILE);
        // printWordFILE(new_draft_email.subject);
        ADVWORDFILE();

        copyWordwWordFILE(&new_draft_email.body, &currentWordFILE);
        // printWordFILE(new_draft_email.body);
        ADVWORDFILE();

        new_draft_email.reply_to = wordToIntFILE(currentWordFILE);
        // printf("%d\n", new_draft_email.reply_to);
        ADVWORDFILE();

        new_draft_email.status_penerima = wordToBooleanFILE(currentWordFILE);
        ADVWORDFILE();

        new_draft_email.status_cc = wordToBooleanFILE(currentWordFILE);
        ADVWORDFILE();

        new_draft_email.star = wordToBooleanFILE(currentWordFILE);
        ADVWORDFILE();
        // printf("i:%d\n", i);
        // printDraftEmail(new_draft_email);printf("\n");
        insertLastDin(draft_email_data, new_draft_email);
    }

}

void printListDin(ListDin l){
    printf("[\n");
    for (int i = 0; i < listLengthDin(l); i++){
        if (i == listLengthDin(l) - 1){
            printDraftEmail(ELMTDin(l, i));
            break;
        }
        printDraftEmail(ELMTDin(l, i));
        printf(",");
    }
    printf("]");
}

void setStar(ListDin *l, int idx, boolean val){
    l->buffer[idx-1].star = val;
}

void setReadStatusPenerima(ListDin *l, int idx, boolean val){
    l->buffer[idx-1].status_penerima = val;
}

void setReadStatusCC(ListDin *l, int idx, boolean val){
    l->buffer[idx-1].status_cc = val;
}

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
