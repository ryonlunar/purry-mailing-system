#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boolean.h"
#include "mesinkata.h"
#include "inbox.h"

int isRunning = 1;

void mainInbox(PrioQueue *inbox, ListDin *star){
    while (isRunning){
        if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            openInbox(inbox,star);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            openStarred(inbox,star);
        }
        if (isRunning){
            printf(">> ");
            STARTWORD();
        }
    }
    printf("|----------------------       Anda keluar dari Daftar Inbox       ----------------------|\n");
}

void openInbox(PrioQueue *inbox, ListDin *star){
    int page = 1;
    int totalpage = length(*inbox)/5;
    if (length(*inbox)%5 != 0){
        totalpage += 1;
    }
    displayPageInbox(*inbox,page);

    while(isRunning){
        printf(">> ");
        STARTWORD();
        if (strcomp("KELUAR", currentWord.TabWord, currentWord.Length)){
            isRunning = 0;
            break;
        } else if (strcomp("LANJUT", currentWord.TabWord, currentWord.Length)){
            page++;
            if (page > totalpage){
                page--;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                        Anda sudah berada di page paling akhir                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageInbox(*inbox,page);
            } else {
                displayPageInbox(*inbox,page);
            }
        } else if (strcomp("SEBELUM", currentWord.TabWord, currentWord.Length)) {
            page--;
            if (page == 0){
                page++;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                         Anda sudah berada di page paling awal                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageInbox(*inbox,page);
            } else {
                displayPageInbox(*inbox,page);
            }
        } else if (strcomp("BACA_PESAN", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailInInbox(*inbox,email_id)){
                    //printDraftEmail();
                } else {
                    printf("Email dengan ID %03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        }  else if (strcomp("STAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailInInbox(*inbox,email_id)){
                    if (isEmailStarred(*star,email_id)){
                        printf("EMAIL%03d telah berada di STARRED.\n");
                    } else {
                        //addStar(star, );
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n");
                    }
                } else {
                    printf("Email dengan ID %03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("UNSTAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailStarred(*star,email_id)){
                    //unstar(star, );
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n");
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n");
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            page = 1;
            displayPageInbox(*inbox,page);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            openStarred(inbox,star);
        } else {
            printf("Input Tidak Sesuai. Silakan Coba Lagi\n");
        }
    }
}

void openStarred(PrioQueue *inbox, ListDin *star){
    int pagestar;
    int totalpagestar = listLengthDin(*star)/5;
    if (listLengthDin(*star)%5 != 0){
        totalpagestar += 1;
    }

    displayPageStarred(*star,pagestar);

    while(isRunning){
        printf(">> ");
        STARTWORD();
        if (strcomp("KELUAR", currentWord.TabWord, currentWord.Length)){
            isRunning = 0;
            break;
        } else if (strcomp("LANJUT", currentWord.TabWord, currentWord.Length)){
            pagestar++;
            if (pagestar > totalpagestar){
                pagestar--;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                        Anda sudah berada di page paling akhir                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageStarred(*star,pagestar);
            } else {
                displayPageStarred(*star,pagestar);
            }
        } else if (strcomp("SEBELUM", currentWord.TabWord, currentWord.Length)) {
            pagestar--;
            if (pagestar == 0){
                pagestar++;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                         Anda sudah berada di page paling awal                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageStarred(*star,pagestar);
            } else {
                displayPageStarred(*star,pagestar);
            }
        } else if (strcomp("BACA_PESAN", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailStarred(*star,email_id) != -1){
                    //printDraftEmail();
                } else {
                    printf("Email dengan ID %03d tidak ada di Daftar Starred.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("STAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailInInbox(*inbox,email_id)){
                    if (isEmailStarred(*star,email_id)){
                        printf("EMAIL%03d telah berada di STARRED.\n");
                    } else {
                        //addStar(star, );
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n");
                    }
                } else {
                    printf("Email dengan ID %03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("UNSTAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            boolean is_email = true;
            char email_prefix[] = "EMAIL";
            int prefix_length = 5;

            if (currentWord.Length < prefix_length) {
                is_email = false;
            } else {
                for (int i = 0; i < prefix_length; i++) {
                    if (currentWord.TabWord[i] != email_prefix[i]) {
                        is_email = false;
                        break;
                    }
                }
            }
            if (is_email) {
                char email_string[10];
                int j = 0;

                for (int i = prefix_length; i < currentWord.Length; i++) {
                    email_string[j] = currentWord.TabWord[i];
                    j++;
                }
                email_string[j] = '\0';
                int email_id = charToInt(email_string);
                if (isEmailStarred(*star,email_id)){
                    //unstar(star, );
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n");
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n");
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            openInbox(inbox,star);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            pagestar = 1;
            displayPageStarred(*star,pagestar);
        } else {
            printf("Input tidak sesuai. Silakan coba lagi\n");
        }
    }
}

void displayPageInbox(PrioQueue inbox, int page){
    if (isEmpty(inbox)){
        printf("[-----------------------------------[ Daftar Inbox ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("|                                INBOX Anda masih kosong                                |\n");
        printf("[---------------------------------------------------------------------------------------]\n");
    }
    else {
        printf("[-------------------------- Anda memiliki %d pesan pada Inbox ---------------------------]\n", length(inbox));
        printf("[-----------------------------------[ Daftar Inbox ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("| %-9s| %-10s| %-22s| %-7s| %-20s| %-8s|\n", "Email ID", "Subject", "Pengirim", "Status", "Timestamp", "Starred");
        
        int i = page*5 - 5;
        int totalpage = length(inbox)/5;
        if (length(inbox)%5 != 0){
            totalpage += 1;
        }

        char* read_status;
        char* star_status;
        if (inbox.buffer[i].status_penerima || inbox.buffer[i].status_cc){
            read_status = "Read";
        } else {
            read_status = "Unread";
        }
        if (inbox.buffer[i].star){
            star_status = "Yes";
        } else {
            star_status = "No";
        }

        while (i<page*5 && i != length(inbox)){
            printf("| EMAIL%03d | Subyek%03d | %-22s| %-7s| %-20s| %-8s|\n",  
                    inbox.buffer[i].email_id,
                    inbox.buffer[i].subject,
                    inbox.buffer[i].sender_id,
                    read_status,
                    inbox.buffer[i].timestamp,
                    star_status);
            i++;
        }
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("[---------------------                Page [%d]/[%d]                 ---------------------]\n", page, totalpage);
    }
}

void displayPageStarred(ListDin star, int page){
    if (isEmptyDin(star)){
        printf("[-----------------------------------[ Daftar Starred ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("|                                Starred Anda masih kosong                                |\n");
        printf("[---------------------------------------------------------------------------------------]\n");
    }
    else {
        printf("[-------------------------- Anda memiliki %d pesan pada Starred ---------------------------]\n", listLengthDin(star));
        printf("[-----------------------------------[ Daftar Starred ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("| %-9s| %-10s| %-22s| %-7s| %-20s|\n", "Email ID", "Subject", "Pengirim", "Status", "Timestamp");
        
        int i = page*5 - 5;
        int totalpage = page/5;
        if (listLengthDin(star)%5 != 0){
            totalpage += 1;
        }

        char* read_status;
        if (star.buffer[i].status_penerima || star.buffer[i].status_cc){
            read_status = "Read";
        } else {
            read_status = "Unread";
        }

        while (i<page*5 && i != listLengthDin(star)){
            printf("| EMAIL%03d | Subyek%03d | %-22s| %-7s| %-17s|\n",  
                    star.buffer[i].email_id,
                    star.buffer[i].subject,
                    star.buffer[i].sender_id,
                    read_status,
                    star.buffer[i].timestamp);
            i++;
        }
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("[---------------------                Page [%d]/[%d]                 ---------------------]\n", page, totalpage);
    }
}

void addStar(ListDin *star, DraftEmail email){
    int check = isEmailStarred(*star,email.email_id);
    if (check == -1){
        int i = 0;
        while (i!=getLastIdxDin(*star)+1 && isEarlierThan(star->buffer[i].timestamp,email.timestamp)){
            i++;
        }
        if (i == getLastIdxDin(*star)+1){
            insertLastDin(star,email);
        } else {
            //insertAt(star,email);
        }
        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n");
    } else {
        printf("EMAIL%03d telah berada di STARRED.\n", email.email_id);
    }
}

void unstar(ListDin *star, DraftEmail *email){
    int check = isEmailStarred(*star,email->email_id);
    if (check == -1){
        printf("EMAIL%03d tidak berada di daftar STARRED.\n", email->email_id);
    } else {
        if (check == getLastIdxDin(*star)){
            deleteLastDin(star,email);
        } else {
            //deleteAt(star,email);
        }
        printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n");
    }
}

boolean isEmailInInbox(PrioQueue inbox, int email_id){
    boolean found = false;
    int i = IDX_HEAD(inbox);

    while (!found && i<length(inbox)){
        if (email_id == inbox.buffer[i].email_id){
            found = true;
        }
        i++;
    }
    return found;
}

int isEmailStarred(ListDin star, int email_id){
    for (int i = 0; i<listLengthDin(star);i++){
        if (star.buffer[i].email_id == email_id){
            return i;
        }
    }
    return -1;
}