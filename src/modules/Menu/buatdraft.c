#include "buatdraft.h"
#include "mesinkata.h"
#include "user.h"

void onOpenDraftEmail(User user, PrioQueue *daftarInbox){

    //printf("sini doang\n");

    Stack currentEmailDraft;
    CreateEmpty(&currentEmailDraft);

    Stack undoRedo;
    CreateEmpty(&undoRedo);

    DraftEmail temp;
    
    //printf("masuk sini\n");

    while(1){

        if(strcomp("BUAT_DRAFT", currentWord.TabWord, currentWord.Length)){

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);

            printf("Masukkan Email Penerima: ");
            STARTWORD();
            newestDraft.penerima.email = currentWord;

            printf("Masukkan Penerima CC: ");
            STARTWORD();
            newestDraft.cc.email = currentWord;

            printf("Masukkan Subjek: ");
            STARTWORD();
            newestDraft.subject = currentWord;

            printf("Masukkan Body: \n");
            STARTWORD();
            newestDraft.body = currentWord;

            currentDateTime(&newestDraft.timestamp);

            Push(&currentEmailDraft, newestDraft);

            printf("Draft berhasil dibuat\n\n");

        }else if(strcomp("BATAL", currentWord.TabWord, currentWord.Length)){

            printf("Draft email berhasil dibatalkan!\n\n");

            break;

        }else if(strcomp("UBAH_DRAFT", currentWord.TabWord, currentWord.Length)){

            DraftEmail newestDraft = InfoTop(currentEmailDraft);

            printf("Masukkan Email Penerima: ");
            STARTWORD();
            newestDraft.penerima.email = currentWord;

            printf("Masukkan Penerima CC: ");
            STARTWORD();
            newestDraft.cc.email = currentWord;

            printf("Masukkan Subjek: ");
            STARTWORD();
            newestDraft.subject = currentWord;

            printf("Masukkan Body: \n");
            STARTWORD();
            newestDraft.body = currentWord;

            currentDateTime(&newestDraft.timestamp);

            Push(&currentEmailDraft, newestDraft);

            printf("Draft berhasil dibuat\n\n");            

        }else if(strcomp("KIRIM_DRAFT", currentWord.TabWord, currentWord.Length)){

            currentDateTime(&InfoTop(currentEmailDraft).timestamp);

            enqueue(&(*daftarInbox), InfoTop(currentEmailDraft));

            printf("Draft Email berhasil dikirim!\n\n");

        }else if(strcomp("LIHAT_DRAFT", currentWord.TabWord, currentWord.Length)){

            printf("Email Penerima: %s\n", InfoTop(currentEmailDraft).penerima.email.TabWord);
            printf("Penerima CC: %s\n", InfoTop(currentEmailDraft).cc.email.TabWord);
            printf("Subjek: %s\n", InfoTop(currentEmailDraft).subject.TabWord);
            printf("Body: \n%s\n", InfoTop(currentEmailDraft).body.TabWord);

        }else if(strcomp("UNDO", currentWord.TabWord, currentWord.Length)){

            Pop(&currentEmailDraft, &temp);
            Push(&undoRedo, temp);

            printf("Perubahan berhasil di-undo\n\n");

        }else if(strcomp("REDO", currentWord.TabWord, currentWord.Length)){

            Pop(&undoRedo, &temp);
            Push(&currentEmailDraft, temp);

            printf("Perubahan berhasil di-redo\n\n");
        }

        printf(">> ");
        STARTWORD();
    }

}