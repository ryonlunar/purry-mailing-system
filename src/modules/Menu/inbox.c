#include <stdio.h>
#include <stdlib.h>
#include "../ADT/boolean.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/prioqueue.h"  
#include "../ADT/listdindraft.h"
#include "../ADT/draftemail.h"
#include "../ADT/datetime.h"
#include "../ADT/mesinkata.h"
#include "../ADT/user.h"
#include "inbox.h"

int isRunning = 1;

void mainInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
void mainInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    while (isRunning){
        if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            openInbox(user,daftar_user,n_user,inbox,star);
            openInbox(user,daftar_user,n_user,inbox,star);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            openStarred(user,daftar_user,n_user,inbox,star);
            openStarred(user,daftar_user,n_user,inbox,star);
        }
        if (isRunning){
            printf(">> ");
            STARTWORD();
        }
    }
    printf("|----------------------       Anda keluar dari Daftar Inbox       ----------------------|\n");
    // panggil main disini
}

void openInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
void openInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    int page = 1;
    int totalpage = lengthPQ(*inbox)/5;
    if (lengthPQ(*inbox)%5 != 0){
        totalpage += 1;
    }
    displayPageInbox(user,*inbox,page);
    displayPageInbox(user,*inbox,page);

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
                displayPageInbox(user,*inbox,page);
                displayPageInbox(user,*inbox,page);
            } else {
                displayPageInbox(user,*inbox,page);
                displayPageInbox(user,*inbox,page);
            }
        } else if (strcomp("SEBELUM", currentWord.TabWord, currentWord.Length)) {
            page--;
            if (page == 0){
                page++;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                         Anda sudah berada di page paling awal                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageInbox(user,*inbox,page);
                displayPageInbox(user,*inbox,page);
            } else {
                displayPageInbox(user,*inbox,page);
                displayPageInbox(user,*inbox,page);
            }
        } else if (strcomp("BACA_PESAN", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    printDraftEmail(inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    int user_id = charToInt(user.id.TabWord);
                    if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].receiver_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_penerima = true;
                    } else if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].cc_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_cc = true;
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        }  else if (strcomp("STAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    if (isEmailStarred(*star,email_id) != -1){
                        printf("EMAIL%03d telah berada di STARRED.\n", email_id);
                    } else {
                        addStar(star,inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n", email_id);
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("UNSTAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailStarred(*star,email_id)!=-1){
                    unstar(star, star->buffer[isEmailStarred(*star,email_id)]);
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            page = 1;
            displayPageInbox(user,*inbox,page);
            displayPageInbox(user,*inbox,page);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            openStarred(user,daftar_user,n_user,inbox,star);
            openStarred(user,daftar_user,n_user,inbox,star);
        } else {
            printf("Input Tidak Sesuai. Silakan Coba Lagi\n");
        }
    }
}

void openStarred(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    int pagestar = 1;
    int totalpagestar = listLengthDin(*star)/5;
    if (listLengthDin(*star)%5 != 0){
        totalpagestar += 1;
    }

    displayPageStarred(user,*inbox,*star,pagestar);
    displayPageStarred(user,*inbox,*star,pagestar);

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
                displayPageStarred(user,*inbox,*star,pagestar);
                displayPageStarred(user,*inbox,*star,pagestar);
            } else {
                displayPageStarred(user,*inbox,*star,pagestar);
                displayPageStarred(user,*inbox,*star,pagestar);
            }
        } else if (strcomp("SEBELUM", currentWord.TabWord, currentWord.Length)) {
            pagestar--;
            if (pagestar == 0){
                pagestar++;
                printf("[---------------------------------------------------------------------------------------]\n");
                printf("|                         Anda sudah berada di page paling awal                         |\n");
                printf("[---------------------------------------------------------------------------------------]\n");
                displayPageStarred(user,*inbox,*star,pagestar);
                displayPageStarred(user,*inbox,*star,pagestar);
            } else {
                displayPageStarred(user,*inbox,*star,pagestar);
                displayPageStarred(user,*inbox,*star,pagestar);
            }
        } else if (strcomp("BACA_PESAN", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailStarred(*star,email_id) != -1){
                    printDraftEmail(inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    int user_id = charToInt(user.id.TabWord);
                    if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].receiver_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_penerima = true;
                    } else if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].cc_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_cc = true;
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Starred.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Starred.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("STAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id)!=-1){
                    if (isEmailStarred(*star,email_id)!=-1){
                        printf("EMAIL%03d telah berada di STARRED.\n", email_id);
                    } else {
                        addStar(star,inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n", email_id);
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("UNSTAR", currentWord.TabWord, currentWord.Length)) {
            ADVWORD();
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailStarred(*star,email_id)!=-1){
                    unstar(star, star->buffer[isEmailStarred(*star,email_id)]);
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            openInbox(user,daftar_user,n_user,inbox,star);
            openInbox(user,daftar_user,n_user,inbox,star);
        } else if (strcomp("DAFTAR_STARRED", currentWord.TabWord, currentWord.Length)){
            pagestar = 1;
            displayPageStarred(user,*inbox,*star,pagestar);
            displayPageStarred(user,*inbox,*star,pagestar);
        } else {
            printf("Input tidak sesuai. Silakan coba lagi\n");
        }
    }
}

void displayPageInbox(User user, PrioQueue inbox, int page){
    if (isEmptyPQ(inbox)){
        printf("[-----------------------------------[ Daftar Inbox ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("|                                INBOX Anda masih kosong                                |\n");
        printf("[---------------------------------------------------------------------------------------]\n");
    }
    else {
        printf("[-------------------------- Anda memiliki %d pesan pada Inbox ---------------------------]\n", lengthPQ(inbox));
        printf("[-----------------------------------[ Daftar Inbox ]------------------------------------]\n");
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("| %-9s| %-10s| %-22s| %-7s| %-20s| %-8s|\n", "Email ID", "Subject", "Pengirim", "Status", "Timestamp", "Starred");
        
        int i = page*5 - 5;
        int totalpage = lengthPQ(inbox)/5;
        if (lengthPQ(inbox)%5 != 0){
            totalpage += 1;
        }

        char* read_status;
        char* star_status;
        boolean read;
        int user_id = charToInt(user.id.TabWord);

        if (user_id == inbox.buffer[i].receiver_id){
            read = inbox.buffer[i].status_penerima;
        } else if (user_id == inbox.buffer[i].cc_id){
            read = inbox.buffer[i].cc_id;
        }

        if (read){
            read_status = "Read";
        } else {
            read_status = "Unread";
        }


        if (inbox.buffer[i].star){
            star_status = "Yes";
        } else {
            star_status = "No";
        }

        while (i<page*5 && i != lengthPQ(inbox)){

            User sender = getUserByID(user_data.contents, USER_CAPACITY, inbox.buffer[i].sender_id);
            char *datetime = dateTimeToString(inbox.buffer[i].timestamp);

            printf("| EMAIL%03d | Subyek%03d | %-22s| %-7s| %-20s| %-8s|\n",  
                    inbox.buffer[i].email_id,
                    inbox.buffer[i].email_id,
                    sender.email.TabWord,
                    read_status,
                    datetime,
                    star_status);
            i++;
        }
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("[---------------------                Page [%d]/[%d]                 ---------------------]\n", page, totalpage);
    }
}

void displayPageStarred(User user, PrioQueue inbox, ListDin star, int page){
void displayPageStarred(User user, PrioQueue inbox, ListDin star, int page){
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
        int totalpage = listLengthDin(star)/5;
        int totalpage = listLengthDin(star)/5;
        if (listLengthDin(star)%5 != 0){
            totalpage += 1;
        }

        char* read_status;
        boolean read;
        int user_id = charToInt(user.id.TabWord);

        if (user_id == inbox.buffer[i].receiver_id){
            read = inbox.buffer[i].status_penerima;
        } else if (user_id == inbox.buffer[i].cc_id){
            read = inbox.buffer[i].cc_id;
        }

        if (read){
            read_status = "Read";
        } else {
            read_status = "Unread";
        }

        while (i<page*5 && i != listLengthDin(star)){

            User sender = getUserByID(user_data.contents, USER_CAPACITY, inbox.buffer[i].sender_id);
            char *datetime = dateTimeToString(inbox.buffer[i].timestamp);

            printf("| EMAIL%03d | Subyek%03d | %-22s| %-7s| %-17s|\n",  
                    inbox.buffer[i].email_id,
                    inbox.buffer[i].email_id,
                    sender.email.TabWord,
                    read_status,
                    datetime);
            i++;
        }
        printf("[---------------------------------------------------------------------------------------]\n");
        printf("[---------------------                Page [%d]/[%d]                 ---------------------]\n", page, totalpage);
    }
}

void addStar(ListDin *star, DraftEmail email){
    int i = 0;
    while (i!=getLastIdxDin(*star)+1 && isEarlierThan(star->buffer[i].timestamp,email.timestamp)){
        i++;
    }
    if (i == getLastIdxDin(*star)+1){
        insertLastDin(star,email);
    } else {
        insertAtDin(star,i,email);
    }
    email.star = true;
}

void unstar(ListDin *star, DraftEmail email){
    int check = isEmailStarred(*star,email.email_id);
    if (check == getLastIdxDin(*star)){
        deleteLastDin(star,&email);
    } else {
        deleteAtDin(star,check);
    }
    email.star = false;
}

int isEmailInInbox(PrioQueue inbox, int email_id){
    int i = IDX_HEAD(inbox);
    while (i < lengthPQ(inbox)) {
        if (email_id == inbox.buffer[i].email_id) {
            return i;
    while (i < length(inbox)) {
        if (email_id == inbox.buffer[i].email_id) {
            return i;
        }
        i++;
    }
    return -1; 
    return -1; 
}

int isEmailStarred(ListDin star, int email_id){
    for (int i = 0; i<listLengthDin(star);i++){
        if (star.buffer[i].email_id == email_id){
            return i;
        }
    }
    return -1;
}

int getEmailId(Word currentWord) {
    char email_prefix[] = "EMAIL";
    int prefix_length = 5;

    if (currentWord.Length <= prefix_length) {
        return -1;
    }
    for (int i = 0; i < prefix_length; i++) {
        if (currentWord.TabWord[i] != email_prefix[i]) {
            return -1;
        }
    }
    char email_string[10];
    int j = 0;

    for (int i = prefix_length; i < currentWord.Length; i++) {
        email_string[j] = currentWord.TabWord[i];
        j++;
    }
    email_string[j] = '\0';
    return charToInt(email_string);
}

int getEmailId(Word currentWord) {
    char email_prefix[] = "EMAIL";
    int prefix_length = 5;

    if (currentWord.Length <= prefix_length) {
        return -1;
    }
    for (int i = 0; i < prefix_length; i++) {
        if (currentWord.TabWord[i] != email_prefix[i]) {
            return -1;
        }
    }
    char email_string[10];
    int j = 0;

    for (int i = prefix_length; i < currentWord.Length; i++) {
        email_string[j] = currentWord.TabWord[i];
        j++;
    }
    email_string[j] = '\0';
    return charToInt(email_string);
}