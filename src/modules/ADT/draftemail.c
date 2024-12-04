#include "draftemail.h"
ListDin draft_email_data;
// how to run: gcc draftemail.c mesinkatafile.c mesinkarakterfile.c datetime.c listdindraft.c

void createEmptyDraftEmail(DraftEmail *draftEmail){
    draftEmail->email_id = 0;
    draftEmail->sender_id = 0;
    draftEmail->receiver_id = 0;
    draftEmail->cc_id = 0;
    DateTime timestamp;
    createEmptyDateTime(&timestamp);
    draftEmail->timestamp = timestamp;
    Word subjectword;
    subjectword.Length = 1;
    subjectword.TabWord[0] = ' ';
    draftEmail->subject = subjectword;

    Word bodyword;
    bodyword.Length = 1;
    bodyword.TabWord[0] = ' ';
    draftEmail->body = bodyword;
    draftEmail->reply_to = 0;
    draftEmail->status_penerima = false;
    draftEmail->status_cc = false;
    draftEmail->star = false;
}

void printDraftEmail(DraftEmail draftEmail){
    printf("Email ID: %d\n", draftEmail.email_id);
    printf("Sender ID: %d\n", draftEmail.sender_id);
    printf("Receiver ID: %d\n", draftEmail.receiver_id);
    printf("CC ID: %d\n", draftEmail.cc_id);
    printDateTime(draftEmail.timestamp);printf("\n");
    printf("Subject: ");printWordFILE(draftEmail.subject);printf("\n");
    printf("Body: ");printWordFILE(draftEmail.body);printf("\n");
    printf("Reply To: %d\n", draftEmail.reply_to);
    printf("Status: %d\n", draftEmail.status_penerima);
    printf("Status CC: %d\n", draftEmail.status_cc);
    printf("Star: %d\n", draftEmail.star);
}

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

void copyDraftEmail(DraftEmail *draftEmail, DraftEmail *draftEmail2){
    draftEmail->email_id = draftEmail2->email_id;
    draftEmail->sender_id = draftEmail2->sender_id;
    draftEmail->receiver_id = draftEmail2->receiver_id;
    draftEmail->cc_id = draftEmail2->cc_id;
    draftEmail->timestamp = draftEmail2->timestamp;
    draftEmail->subject = draftEmail2->subject; 
    draftEmail->body = draftEmail2->body;
    draftEmail->reply_to = draftEmail2->reply_to;
    draftEmail->status_penerima = draftEmail2->status_penerima;
    draftEmail->status_cc = draftEmail2->status_cc;
    draftEmail->star = draftEmail2->star;
}


// int main(){
//     CreateListDin(&draft_email_data, 100);
//     int n_draft_email;

//     readDraftEmailCFG(&n_draft_email, &draft_email_data, "../../../config/default");
//     int neff = NEFFDin(draft_email_data);
//     for (int i = 0; i < n_draft_email; i++){
//         printDraftEmail(draft_email_data.buffer[i]);printf("\n");
//     }

//     // DraftEmail copy_draft_email;
//     // copyDraftEmail(&copy_draft_email, &draft_email_data.buffer[0]);
//     // printDraftEmail(copy_draft_email);
//     return 0;
// }
