#include "draftemail.h"

void createEmptyDraftEmail(DraftEmail *draft_email){
    cpyStringToWord('0', &draft_email->email_id, false);
    createEmptyUser(&draft_email->pengirim);
    createEmptyUser(&draft_email->penerima);
    draft_email->is_read_penerima = false;
    createEmptyUser(&draft_email->cc);
    draft_email->is_read_cc = false;
    cpyStringToWord("", &draft_email->subject, false);
    cpyStringToWord("", &draft_email->body, false);
}

void printDraftEmail(DraftEmail draft_email){
    printf("Email ID: %s\n", draft_email.email_id.TabWord);
    printf("Pengirim: %s\n", draft_email.pengirim.email.TabWord);
    printf("Penerima: %s\n", draft_email.penerima.email.TabWord);
    printf("Is Read Penerima: %s\n", draft_email.is_read_penerima ? "true" : "false");
    printf("CC: %s\n", draft_email.cc.email.TabWord);
    printf("Is Read CC: %s\n", draft_email.is_read_cc ? "true" : "false");
    printf("Subject: %s\n", draft_email.subject.TabWord);
    printf("Body: %s\n", draft_email.body.TabWord);
}

