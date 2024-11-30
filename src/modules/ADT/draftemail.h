#ifndef __DRAFT_EMAIL_H_
#define __DRAFT_EMAIL_H_

#include "mesinkatafile.h"
#include "boolean.h"
#include "mesinkarakterfile.h"
#include "stdlib.h"
#include "stdio.h"
#include "datetime.h"
#include "listdindraft.h"

typedef struct DraftEmail
{
    int email_id;
    int sender_id;
    int receiver_id;
    int cc_id;
    DateTime timestamp;
    Word subject;
    Word body;
    int reply_to;
    boolean status_penerima;
    boolean status_cc;
} DraftEmail;

extern ListDin draft_email_data;
/*  Kamus Umum */
#define IDX_MIN 0
/* Indeks minimum list */
#define IDX_UNDEF -1
/* Indeks tak terdefinisi*/

#define getDraftEmailID(DE) (DE).email_id
#define getDraftEmailSenderID(DE) (DE).sender_id
#define getDraftEmailReceiverID(DE) (DE).receiver_id
#define getDraftEmailCCID(DE) (DE).cc_id
#define getDraftEmailTimestamp(DE) (DE).timestamp
#define getDraftEmailSubject(DE) (DE).subject
#define getDraftEmailBody(DE) (DE).body
#define getDraftEmailReplyTo(DE) (DE).reply_to
#define getDraftEmailStatus(DE) (DE).status_penerima
#define getDraftEmailStatusCC(DE) (DE).status_cc

void createEmptyDraftEmail(DraftEmail *draftEmail);

void createDraftEmail(DraftEmail *draftEmail, Word email_id, Word sender_id, Word receiver_id, Word cc_id, Word subject, Word body, Word reply_to, Word status, Word status_cc);

void printBody(DraftEmail draftEmail);

void printDraftEmail(DraftEmail draftEmail);

void readDraftEmailCFG(int *n_draftEmail, ListDin *draft_email_data, char * path);

void removeNewLine(char *str);

#endif
