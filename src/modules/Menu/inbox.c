#include <stdio.h>
#include <stdlib.h>
#include "boolean.h"
#include "mesinkata.h"
#include "inbox.h"

void openInbox(PrioQueue *inbox, ListDin *star){
    int page;
    int pagestar;
    int totalpage = length(*inbox)/5;
    if (length(*inbox)%5 != 0){
        totalpage += 1;
    }
    int totalpagestar = listLengthDin(*star)/5;
    if (listLengthDin(*star)%5 != 0){
        totalpagestar += 1;
    }

    while(1){
        if (strcomp("DAFTAR_INBOX", currentWord.TabWord, currentWord.Length)){
            page = 1;
            displayPageInbox(*inbox,page);
            printf(">> ");
            STARTWORD();
            printf("\n");
            while(strcomp("LANJUT",currentWord.TabWord, currentWord.Length) || strcomp("SEBELUM",currentWord.TabWord, currentWord.Length)){
                if (strcomp("LANJUT",currentWord.TabWord, currentWord.Length)){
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
                } else if (strcomp("SEBELUM",currentWord.TabWord, currentWord.Length)){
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
                }
                printf(">> ");
                STARTWORD();
                printf("\n");
            }
        } else if (strcomp("BACA_PESAN",currentWord.TabWord, currentWord.Length)){
            ADVWORD();
            //belum selesai
        } else if (strcomp("DAFTAR_STARRED",currentWord.TabWord, currentWord.Length)){
            pagestar = 1;
            displayPageStarred(*star,pagestar);
            printf(">> ");
            STARTWORD();
            printf("\n");
            while(strcomp("LANJUT",currentWord.TabWord, currentWord.Length) || strcomp("SEBELUM",currentWord.TabWord, currentWord.Length)){
                if (strcomp("LANJUT",currentWord.TabWord, currentWord.Length)){
                    pagestar++;
                    if (pagestar > totalpagestar){
                        pagestar--;
                        printf("[---------------------------------------------------------------------------------------]\n");
                        printf("|                        Anda sudah berada di page paling akhir                         |\n");
                        printf("[---------------------------------------------------------------------------------------]\n");
                        displayPageStarred(*star,page);
                    } else {
                        displayPageStarred(*star,page);
                    }
                } else if (strcomp("SEBELUM",currentWord.TabWord, currentWord.Length)){
                    pagestar--;
                    if (pagestar == 0){
                        pagestar++;
                        printf("[---------------------------------------------------------------------------------------]\n");
                        printf("|                         Anda sudah berada di page paling awal                         |\n");
                        printf("[---------------------------------------------------------------------------------------]\n");
                        displayPageStarred(*star,page);
                    } else {
                        displayPageStarred(*star,page);
                    }
                }
                printf(">> ");
                STARTWORD();
                printf("\n");
            }
        } else if (strcomp("STAR",currentWord.TabWord, currentWord.Length)){
            //belum selesai
        } else if (strcomp("UNSTAR",currentWord.TabWord, currentWord.Length)){
            //belum selesai
        } else if (strcomp("KELUAR",currentWord.TabWord, currentWord.Length)){
            //manggil main()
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

void addStar(PrioQueue *inbox, ListDin *star, int id){
    int check = isEmailStarred;
    if (check == -1){
        // masukin ke listdin berdasarkan timestamp
        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n");
    } else {
        printf("EMAIL%03d telah berada di STARRED.\n", star->buffer[id].email_id);
    }
}

void unstar(PrioQueue *inbox, ListDin *star, int id){
    int check = isEmailStarred;
    if (check == -1){
        printf("EMAIL%03d tidak berada di daftar STARRED.\n", star->buffer[id].email_id);
    } else {
        deleteStar(star,check);
        printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n");
    }
}

void deleteStar(ListDin *star, int idx){
    for (int i = idx; i < star->nEff - 1; i++) {
        star->buffer[i] = star->buffer[i + 1]; 
    }
    star->nEff--; 
}

boolean isEmailInInbox(PrioQueue inbox, int id){
    boolean found = false;
    int i = IDX_HEAD(inbox);

    while (!found && i<length(inbox)){
        if (id == inbox.buffer[i].email_id){
            found = true;
        }
        i++;
    }
    return found;
}

int isEmailStarred(ListDin star, int id){
    for (int i = 0; i<listLengthDin(star);i++){
        if (star.buffer[i].email_id == id){
            return i;
        }
    }
    return -1;
}