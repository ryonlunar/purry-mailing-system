#include "draftemail.h"

void createEmptyDraftEmail(DraftEmail *draftEmail){
    draftEmail->email_id = 0;
    draftEmail->sender_id = 0;
    draftEmail->receiver_id = 0;
    draftEmail->cc_id = 0;
    Timestamp timestamp;
    createTimestamp(&timestamp, 0, 0, 0, 0, 0);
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
    draftEmail->status = false;
}

void printDraftEmail(DraftEmail draftEmail){
    printf("Email ID: %d\n", draftEmail.email_id);
    printf("Sender ID: %d\n", draftEmail.sender_id);
    printf("Receiver ID: %d\n", draftEmail.receiver_id);
    printf("CC ID: %d\n", draftEmail.cc_id);
    printTimestamp(draftEmail.timestamp);
    printWordFILE(draftEmail.subject);
    printWordFILE(draftEmail.body);
    printf("Reply To: %d\n", draftEmail.reply_to);
    printf("Status: %d\n", draftEmail.status);
}

void readDraftEmailCFG(int *n_draftEmail, ListDin *draft_email_data){
    STARTWORDFILE();
    *n_draftEmail = wordToIntFILE(currentWord);
    ADVWORDFILE();

    for(int i = 0; i < *n_draftEmail; i++){
        DraftEmail new_draft_email;
        createEmptyDraftEmail(&new_draft_email);
        
        new_draft_email.email_id = wordToIntFILE(currentWord);
        printf("%d\n", new_draft_email.email_id);
        ADVWORDFILE();

        new_draft_email.sender_id = wordToIntFILE(currentWord);
        printf("%d\n", new_draft_email.sender_id);
        ADVWORDFILE();

        new_draft_email.receiver_id = wordToIntFILE(currentWord);
        printf("%d\n", new_draft_email.receiver_id);
        ADVWORDFILE();

        new_draft_email.cc_id = wordToIntFILE(currentWord);
        printf("%d\n", new_draft_email.cc_id);
        ADVWORDFILE();

        new_draft_email.timestamp = wordToTimestampFILE(currentWord);
        printTimestamp(new_draft_email.timestamp);printf("\n");
        ADVWORDFILE();

        new_draft_email.subject = currentWord;
        printWordFILE(new_draft_email.subject);
        ADVWORDFILE();

        new_draft_email.body = currentWord;
        printWordFILE(new_draft_email.body);
        ADVWORDFILE();

        new_draft_email.reply_to = wordToIntFILE(currentWord);
        printf("%d\n", new_draft_email.reply_to);
        ADVWORDFILE();

        insertLastDin(draft_email_data, new_draft_email);
    }

}

void removeNewLine(char *str) {
    int len = 0;
    // Find the length of the string
    while (str[len] != '\0') {
        len++;
        if (len > 0 && str[len] == '\n') {
            str[len] = '\0';  // Remove newline
        }
    }
}


int main(){
    ListDin draft_email_data;
    int n_draft_email;

    readDraftEmailCFG(&n_draft_email, &draft_email_data);
    int neff = NEFFDin(draft_email_data);

    for (int i = 0; i < n_draft_email; i++){
        printf("%d\n", neff);
        printDraftEmail(draft_email_data.buffer[1]);
    }

    return 0;
}
