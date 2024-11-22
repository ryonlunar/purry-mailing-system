#ifndef __DRAFT_EMAIL_H_
#define __DRAFT_EMAIL_H_

#include "mesinkata.h"
#include "user.h"

typedef struct 
{
    Word email_id; //id pengirim
    User pengirim;
    User penerima;
    boolean is_read_penerima; 
    User cc; 
    boolean is_read_cc; 
    //DateTime timestamp;
    Word subject; 
    Word body; 
} DraftEmail;

void createEmptyDraftEmail(DraftEmail *draft_email);

void printDraftEmail(DraftEmail draft_email);

void copyDraftEmail(DraftEmail *draft_email_output, DraftEmail *draft_email_copy);

#endif