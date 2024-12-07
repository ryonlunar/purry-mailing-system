#include "buatdraft.h"
#include "../ADT/draftemail.h"
#include "../ADT/prioqueue.h"
#include "../ADT/stack.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/mesinkata.h"
#include "../ADT/user.h"
#include "../ADT/listdindraft.h"

#define CYN   "\x1B[36m"
#define BOLD  "\x1B[1m"
#define RESET "\x1B[0m"


void onOpenDraftEmail(User user, ListStatik daftar_user, int n_user, PrioQueue *daftar_inbox){

    Stack current_email_draft;
    CreateEmpty(&current_email_draft);

    Stack undoRedo;
    CreateEmpty(&undoRedo);

    DraftEmail temp;
    createEmptyDraftEmail(&temp);

    while(1){

        printf(BOLD CYN">> [~] > [DE] "RESET);
        STARTWORD();

        int wordcount = 0;

        while (!EndWord){
            lowerCase(currentWord.TabWord);
            wordcount++;
            ADVWORD();
        }

        if(wordcount != 1){
            printf("Command tidak valid\n");
            continue;
        }

        //clear stdin
        while ((getchar()) != '\n');

        lowerCase(currentWord.TabWord);

        if(strcomp("buat_draft", currentWord.TabWord, currentWord.Length)){

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);

            printf("Masukkan Email Penerima: ");  
            inputCommand("",&currentWord);
            newestDraft.receiver_id = getIDByEmail(daftar_user, n_user, currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Penerima CC: ");
            inputCommand("",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Subjek: ");
            inputLongCommand("",&currentWord);
            copyWordwWordFILE(&newestDraft.subject, &currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Body: \n");
            inputLongCommand("",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            //clear stdin
            // while ((getchar()) != '\n');
            newestDraft.sender_id = charToInt(user.id.TabWord);
            setToCurrentTime(&newestDraft.timestamp);
            Push(&current_email_draft, newestDraft);
            printf("\nDraft berhasil dibuat\n\n");

        }else if(strcomp("batal", currentWord.TabWord, currentWord.Length)){

            printf("Draft email berhasil dibatalkan!\n\n");
            break;

        }else if(strcomp("ubah_draft", currentWord.TabWord, currentWord.Length)){

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);
            copyDraftEmail(&newestDraft, &InfoTop(current_email_draft));
            // DraftEmail newestDraft = InfoTop(current_email_draft);

            printf("Masukkan Email Penerima: ");  
            inputCommand("",&currentWord);
            newestDraft.receiver_id = getIDByEmail(daftar_user, n_user, currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Penerima CC: ");
            inputCommand("",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Subjek: ");
            inputLongCommand("",&currentWord);
            copyWordwWordFILE(&newestDraft.subject, &currentWord);

            //clear stdin
            // while ((getchar()) != '\n');

            printf("Masukkan Body: \n");
            inputLongCommand("",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            //clear stdin
            // while ((getchar()) != '\n');
            
            newestDraft.sender_id = charToInt(user.id.TabWord);

            setToCurrentTime(&newestDraft.timestamp);

            Push(&current_email_draft, newestDraft);

            printf("\nDraft berhasil diubah\n\n");     

        }else if(strcomp("kirim_draft", currentWord.TabWord, currentWord.Length)){
            
            setToCurrentTime(&InfoTop(current_email_draft).timestamp);

            InfoTop(current_email_draft).email_id = listLengthDin(draft_email_data)+1;

            enqueueAscPQ(&(*daftar_inbox), InfoTop(current_email_draft));

            insertLastDin(&draft_email_data, InfoTop(current_email_draft));

            printf("Draft Email berhasil dikirim!\n\n");

        }else if(strcomp("lihat_draft", currentWord.TabWord, currentWord.Length)){

            printf("Email Penerima: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).receiver_id).TabWord);
            printf("Penerima CC: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).cc_id).TabWord);
            printf("Subjek: %s\n", InfoTop(current_email_draft).subject.TabWord);
            printf("Body: \n%s\n", InfoTop(current_email_draft).body.TabWord);

        }else if(strcomp("undo", currentWord.TabWord, currentWord.Length)){

            Pop(&current_email_draft, &temp);
            Push(&undoRedo, temp);

            printf("Perubahan berhasil di-undo\n\n");

        }else if(strcomp("redo", currentWord.TabWord, currentWord.Length)){

            Pop(&undoRedo, &temp);
            Push(&current_email_draft, temp);

            printf("Perubahan berhasil di-redo\n\n");
        } else if(strcomp("selesai", currentWord.TabWord, currentWord.Length)){
            break;
        } else {
            printf("Command tidak valid.\n");
            printf("ketik tombol 'selesai' untuk keluar dari menu draft\n");
        }
    }

}