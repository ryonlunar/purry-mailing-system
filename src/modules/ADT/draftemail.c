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

void copyDraftEmail(DraftEmail *draft_email_output, DraftEmail *draft_email_copy){
    cpyStringToWord(draft_email_copy->email_id.TabWord, &draft_email_output->email_id, true);
    cpyStringToWord(draft_email_copy->pengirim.email.TabWord, &draft_email_output->pengirim.email, true);
    cpyStringToWord(draft_email_copy->penerima.email.TabWord, &draft_email_output->penerima.email, true);
    draft_email_output->is_read_penerima = draft_email_copy->is_read_penerima;
    cpyStringToWord(draft_email_copy->cc.email.TabWord, &draft_email_output->cc.email, true);
    draft_email_output->is_read_cc = draft_email_copy->is_read_cc;
    cpyStringToWord(draft_email_copy->subject.TabWord, &draft_email_output->subject, true);
    cpyStringToWord(draft_email_copy->body.TabWord, &draft_email_output->body, false);
};

