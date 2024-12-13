#include "buatdraft.h"
#include "../ADT/draftemail.h"
#include "../ADT/prioqueue.h"
#include "../ADT/stack.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/mesinkata.h"
#include "../ADT/user.h"
#include "../ADT/listdindraft.h"
#include "style.h"


void onOpenDraftEmail(User user, ListStatik daftar_user, int n_user, int *n_draft_email){

    Stack current_email_draft;
    CreateEmpty(&current_email_draft);

    Stack undoRedo;
    CreateEmpty(&undoRedo);

    DraftEmail temp;
    createEmptyDraftEmail(&temp);

    while(1){
        printf(BOLD CYN"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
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
 
            inputCommand("Masukkan Email Penerima: ",&currentWord);
            newestDraft.receiver_id = getIDByEmail(daftar_user, n_user, currentWord);

            inputCommand("Masukkan Penerima CC: ",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            inputLongCommand("Masukkan Subjek: ",&currentWord);
            copyWordwWordFILE(&newestDraft.subject, &currentWord);

            inputLongCommand("Masukkan Body: \n",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            if(!checkValidDraftEmail(newestDraft.receiver_id, newestDraft.cc_id, newestDraft.subject.TabWord, newestDraft.body.TabWord)){
                printf("Draft gagal dibuat\n\n");
                continue;
            }

            newestDraft.sender_id = charToInt(user.id.TabWord);
            setToCurrentTime(&newestDraft.timestamp);
            Push(&current_email_draft, newestDraft);
            printf("\nDraft berhasil dibuat\n\n");

            CreateEmpty(&undoRedo);

        }else if(strcomp("batal", currentWord.TabWord, currentWord.Length)){

            printf("Draft email berhasil dibatalkan!\n\n");
            break;

        }else if(strcomp("ubah_draft", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(undoRedo)){
                printf("Tidak ada perubahan yang bisa di-ubah\n\n");
                continue;;
            }

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);
            copyDraftEmail(&newestDraft, &InfoTop(current_email_draft));
            // DraftEmail newestDraft = InfoTop(current_email_draft);

            inputCommand("Masukkan Email Penerima : ",&currentWord);
            newestDraft.receiver_id = getIDByEmail(daftar_user, n_user, currentWord);

            inputCommand("Masukkan Penerima CC: ",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            inputLongCommand("Masukkan Subjek: ",&currentWord);
            copyWordwWordFILE(&newestDraft.subject, &currentWord);

            inputLongCommand("Masukkan Body: \n",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            if(!checkValidDraftEmail(newestDraft.receiver_id, newestDraft.cc_id, newestDraft.subject.TabWord, newestDraft.body.TabWord)){
                printf("Draft email gagal diubah\n\n");
                continue;
            }
            
            newestDraft.sender_id = charToInt(user.id.TabWord);

            setToCurrentTime(&newestDraft.timestamp);

            Push(&current_email_draft, newestDraft);

            printf("\nDraft berhasil diubah\n\n");

            CreateEmpty(&undoRedo);

        }else if(strcomp("kirim_draft", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(current_email_draft)){
                printf("Tidak ada draft email yang bisa dikirim\n\n");
                continue;
            }
            
            setToCurrentTime(&InfoTop(current_email_draft).timestamp);

            InfoTop(current_email_draft).email_id = listLengthDin(draft_email_data)+1;

            insertLastDin(&draft_email_data, InfoTop(current_email_draft));

            (*n_draft_email)++;

            printf("Draft Email berhasil dikirim!\n\n");
            printf(SOUND);

        }else if(strcomp("lihat_draft", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(current_email_draft)){
                printf("Tidak ada draft email yang bisa dilihat\n\n");
                continue;;
            }

            printf("Email Penerima: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).receiver_id).TabWord);
            printf("Penerima CC: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).cc_id).TabWord);
            printf("Subjek: %s\n", InfoTop(current_email_draft).subject.TabWord);
            printf("Body: \n%s\n\n", InfoTop(current_email_draft).body.TabWord);

        }else if(strcomp("undo", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(current_email_draft)){
                printf("Tidak ada perubahan yang bisa di-undo\n\n");
                continue;
            }

            Pop(&current_email_draft, &temp);
            Push(&undoRedo, temp);

            printf("Perubahan berhasil di-undo\n\n");

        }else if(strcomp("redo", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(undoRedo)){
                printf("Tidak ada perubahan yang bisa di-redo\n\n");
                continue;
            }
            Pop(&undoRedo, &temp);
            Push(&current_email_draft, temp);

            printf("Perubahan berhasil di-redo\n\n");
        } else if(strcomp("enkripsi", currentWord.TabWord, currentWord.Length)){

            if(IsEmpty(current_email_draft)){
                printf("Tidak ada draft yang bisa di-enkripsi\n\n");
                continue;
            }

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);
            copyDraftEmail(&newestDraft, &InfoTop(current_email_draft));

            enkripsi(&newestDraft.body);
            Push(&current_email_draft, newestDraft);

            printf("Email Penerima: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).receiver_id).TabWord);
            printf("Penerima CC: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).cc_id).TabWord);
            printf("Subjek: %s\n", InfoTop(current_email_draft).subject.TabWord);
            printf("Body: \n%s\n\n", InfoTop(current_email_draft).body.TabWord);
        
        } else if(strcomp("dekripsi", currentWord.TabWord, currentWord.Length)){

            if(IsEmpty(current_email_draft)){
                printf("Tidak ada draft yang bisa di-dekripsi\n\n");
                continue;
            }

            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);
            copyDraftEmail(&newestDraft, &InfoTop(current_email_draft));

            dekripsi(&newestDraft.body);
            Push(&current_email_draft, newestDraft);

            printf("Email Penerima: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).receiver_id).TabWord);
            printf("Penerima CC: %s\n", getEmailByID(daftar_user, n_user, InfoTop(current_email_draft).cc_id).TabWord);
            printf("Subjek: %s\n", InfoTop(current_email_draft).subject.TabWord);
            printf("Body: \n%s\n\n", InfoTop(current_email_draft).body.TabWord);
        
        } else if(strcomp("help", currentWord.TabWord, 4)){
            showBuatDraftHelp();
        }
        else if(strcomp("selesai", currentWord.TabWord, 7)){
            printf("Anda akan keluar dari menu draft\n");
            break;
        } else {
            printf("Command tidak valid.\n");
            printf("ketik tombol 'selesai' atau 'batal' untuk keluar dari menu draft\n");
        }
    }

}

boolean checkValidDraftEmail(int id_penerima, int id_cc, char * subject, char * body){
    boolean isValid = true;
    if(id_penerima == -1){
        printf("Email penerima tidak ditemukan\n");
        isValid = false;
    }

    if(id_cc == id_penerima && id_penerima != -1){
        printf("Email penerima CC tidak boleh sama dengan email penerima\n");
        isValid = false;
    }

    if(isStringEmpty(subject) || isStringEmpty(body)){
        printf("Subject dan body tidak boleh kosong\n");
        isValid = false;
    }

    return isValid;
}

void showBuatDraftHelp() {
    const char *menuItems[] = {
        "buat_draft          - Membuat draft email",
        "ubah_draft          - Mengubah draft email",
        "undo                - Mengembalikan perubahan terakhir",
        "redo                - Mengulangi perubahan terakhir",
        "enkripsi            - Mengenkripsi draft email",
        "dekripsi            - Mendekripsi draft email",
        "batal               - Membatalkan pembuatan draft email",
        "kirim_draft         - Mengirim draft email",
        "lihat_draft         - Melihat draft email",
        "selesai             - Keluar dari menu draft"
    };
    const int menuLength = sizeof(menuItems) / sizeof(menuItems[0]);

    // Determine the maximum content width dynamically
    int maxContentWidth = 0;
    for (int i = 0; i < menuLength; i++) {
        int length = getStringLength(menuItems[i]);
        if (length > maxContentWidth) {
            maxContentWidth = length;
        }
    }
    // maxContentWidth++;

    // Add padding for borders
    int totalWidth = maxContentWidth + 4;

    // Print the border and title
    printBorderLineColor("╔", "╗", "═", totalWidth, BOLD CYN);
    printf(BOLD CYN "║ " RESET "%-*s" BOLD CYN "   ║\n" RESET, maxContentWidth, "Help Buat Draft Menu");
    printBorderLineColor("╠", "╣", "═", totalWidth, BOLD CYN);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(BOLD CYN "║ " RESET "%-*s" BOLD CYN "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLineColor("╚", "╝", "═", totalWidth, BOLD CYN);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'buat_draft;')\n");
}