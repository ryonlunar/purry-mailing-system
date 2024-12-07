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

#define RED   "\x1B[31m"
#define GRN   "\x1B[32m"
#define YEL   "\x1B[33m"
#define BLU   "\x1B[34m"
#define MAG   "\x1B[35m"
#define CYN   "\x1B[36m"
#define WHT   "\x1B[37m"
#define BOLD  "\x1B[1m"
#define RESET "\x1B[0m"

int isRunning = 1;

void mainInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    Word input;

    isRunning = 1;


    while (isRunning){
        PrioQueue starred_inbox;
        CreatePrioQueue(&starred_inbox);
        for(int i = 0; i < n_draft_email; i++){
            if(inbox->buffer[i].star){
                enqueueAscPQ(&starred_inbox, inbox->buffer[i]);
            }
        }

        if (isRunning){
            inputLongCommand(BOLD MAG">> [~] > [IB] "RESET, &input);
        }

        lowerCase(input.TabWord);

        if (strcompFILE("daftar_inbox", input.TabWord)){
            openInbox(user,daftar_user,n_user,inbox,star);
        } else if (strcompFILE("daftar_starred", input.TabWord)){
            openStarred(user,daftar_user,n_user, &starred_inbox,star);
        } else if (strcompFILE("keluar", input.TabWord)){
            isRunning = 0;
        } else {
            printf("Input tidak valid. Silakan coba lagi\n");
            printf("Atau tekan 'KELUAR' untuk keluar dari Daftar Inbox\n");
        }
    }
    printf("|----------------------       Anda keluar dari Daftar Inbox       ----------------------|\n");
    // panggil main disini
}

void openInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    Word input;
    char command[NMax + 1];
    char parameter[NMax + 1];
    int email_id = -1;

    int page = 1;
    int totalpage = lengthPQ(*inbox)/5;
    if (lengthPQ(*inbox)%5 != 0){
        totalpage += 1;
    }
    displayPageInbox(user,*inbox,page);
    displayPageInbox(user,*inbox,page);

    while(isRunning){
        inputLongCommand(BOLD MAG">> [~] > [IB] > [View] "RESET, &input);
        parseCommand(&input, command, parameter, &email_id);
        lowerCase(input.TabWord);
        lowerCase(command);

        if (strcompFILE("keluar", input.TabWord)){
            isRunning = 0;
            break;
        } else if (strcompFILE("lanjut", input.TabWord)){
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
        } else if (strcompFILE("sebelum", input.TabWord)) {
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
        } else if (strcompFILE("baca_pesan", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    bacaPesanDisplay(inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    int user_id = charToInt(user.id.TabWord);

                    if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].receiver_id){ //update status penerima
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_penerima = true;;
                        setReadStatusPenerima(star, email_id, true);

                    } else if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].cc_id){ //update status cc
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_cc = true;
                        setReadStatusCC(star, email_id, true);
                    }

                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        }  else if (strcompFILE("star", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    if (isEmailStarred(*star,email_id) != 0){
                        printf("EMAIL%03d telah berada di STARRED.\n", email_id);
                    } else {
                        // addStar(star,inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                        setStar(star,email_id,true);
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].star = true;
                        printf("apakah email star: %d\n", isEmailStarred(*star,email_id));
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n", email_id);
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("unstar", command)) {
            if (email_id != -1){
                if (isEmailStarred(*star,email_id)!=0){
                    // unstar(star, star->buffer[isEmailStarred(*star,email_id)]);
                    setStar(star,email_id,false);
                    inbox->buffer[isEmailInInbox(*inbox,email_id)].star = false;
                    printf("apakah email star: %d\n", isEmailStarred(*star,email_id));
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("daftar_inbox", input.TabWord)){
            page = 1;
            displayPageInbox(user,*inbox,page);
        } else if(strcompFILE("kembali", input.TabWord)){
            break;
        }
        else {
            printf("Input Tidak Sesuai. Silakan Coba Lagi.\n");
            printf("Atau tekan 'KEMBALI' untuk kembali ke menu sebelumnya.\n");
        }
    }
}

void openStarred(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    Word input;
    char command[NMax + 1];
    char parameter[NMax + 1];
    int email_id;

    int pagestar = 1;
    int totalpagestar = lengthPQ(*inbox)/5;
    if (lengthPQ(*inbox)%5 != 0){
        totalpagestar += 1;
    }

    displayPageStarred(user,*inbox,*star,pagestar);
    displayPageStarred(user,*inbox,*star,pagestar);

    while(isRunning){
        inputLongCommand(BOLD MAG">> [~] > [IB]" RESET YEL " > [Star] "RESET, &input);
        parseCommand(&input, command, parameter, &email_id);
        lowerCase(input.TabWord);
        lowerCase(command);

        if (strcompFILE("keluar", input.TabWord)){
            isRunning = 0;
            break;
        } else if (strcompFILE("lanjut", input.TabWord)){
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
        } else if (strcompFILE("sebelum", input.TabWord)) {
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
        } else if (strcompFILE("baca_pesan", command)) {
            if (email_id != -1){
            int email_id = getEmailId(currentWord);
            if (email_id != -1){
                if (isEmailStarred(*star,email_id) != -1){
                    printDraftEmail(inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    int user_id = charToInt(user.id.TabWord);
                    if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].receiver_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_penerima = true;
                        setReadStatusPenerima(star, email_id, true);
                    } else if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].cc_id){
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_cc = true;
                        setReadStatusCC(star,email_id,true);
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Starred.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Starred.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("star", command)) {
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id)!=-1){
                    if (isEmailStarred(*star,email_id)!=0){
                        printf("EMAIL%03d telah berada di STARRED.\n", email_id);
                    } else {
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].star = true;
                        setStar(star,email_id,true);
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n", email_id);
                    }
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("unstar", command)) {
            if (email_id != -1){
                if (isEmailStarred(*star,email_id)!=0){
                    inbox->buffer[isEmailInInbox(*inbox,email_id)].star = false;
                    setStar(star,email_id,false);
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                    break;
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("daftar_starred", input.TabWord)){
            pagestar = 1;
            displayPageStarred(user,*inbox,*star,pagestar);
        } else if (strcompFILE("kembali", input.TabWord)){
            break;
        } else {
            printf("Input tidak sesuai. Silakan coba lagi\n");
            printf("Atau tekan 'KEMBALI' untuk kembali ke menu sebelumnya.\n");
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

        while (i<page*5 && i != lengthPQ(inbox)){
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

            User sender = getUserByID(user_data, USER_CAPACITY, inbox.buffer[i].sender_id);
            char *datetime = dateTimeToString(inbox.buffer[i].timestamp);
            char email_truncate[23];
            char subject_truncate[11];
            truncate_string(sender.email.TabWord, email_truncate, 22);
            truncate_string(inbox.buffer[i].subject.TabWord, subject_truncate, 10);

            printf("| EMAIL%03d | %-10s| %-22s| %-7s| %-20s| %-8s|\n",  
                    inbox.buffer[i].email_id,
                    subject_truncate,
                    email_truncate,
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
    if (isEmptyPQ(inbox)){
        printf("[-----------------------------------[ Daftar Starred ]------------------------------------]\n");
        printf("[-----------------------------------------------------------------------------------------]\n");
        printf("|                                Starred Anda masih kosong                                |\n");
        printf("[-----------------------------------------------------------------------------------------]\n");
    }
    else {
        printf("[-------------------------- Anda memiliki %d pesan pada Starred ---------------------------]\n", lengthPQ(inbox));
        printf("[-----------------------------------[ Daftar Starred ]------------------------------------]\n");
        printf("[-----------------------------------------------------------------------------------------]\n");
        printf("| %-9s| %-11s| %-23s| %-8s| %-29s|\n", "Email ID", "Subject", "Pengirim", "Status", "Timestamp");
        
        int i = page*5 - 5;
        int totalpage = lengthPQ(inbox)/5;
        if (lengthPQ(inbox)%5 != 0){
            totalpage += 1;
        }

        while (i<page*5 && i != lengthPQ(inbox)){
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

            User sender = getUserByID(user_data, USER_CAPACITY, inbox.buffer[i].sender_id);
            char *datetime = dateTimeToString(inbox.buffer[i].timestamp);
            char email_truncate[24];
            char subject_truncate[12];
            truncate_string(sender.email.TabWord, email_truncate, 23);
            truncate_string(inbox.buffer[i].subject.TabWord, subject_truncate, 11);

            printf("| EMAIL%03d | %-11s| %-23s| %-8s| %-29s|\n",  
                    inbox.buffer[i].email_id,
                    subject_truncate,
                    email_truncate,
                    read_status,
                    datetime);
            i++;
        }
        printf("[-----------------------------------------------------------------------------------------]\n");
        printf("[----------------------                Page [%d]/[%d]                 ----------------------]\n", page, totalpage);
    }
}

void bacaPesanDisplay(DraftEmail email){
    printf("\n");
    printf("[-----------------------------------[ Baca Pesan ]--------------------------------------]\n");
    printf("[---------------------------------------------------------------------------------------]\n");
    printf("| Email ID: EMAIL%03d\n", email.email_id);
    printf("| Subject: %s\n", email.subject.TabWord);
    printf("| Pengirim: %s\n", getUserByID(user_data, USER_CAPACITY, email.sender_id).email.TabWord);
    printf("| Penerima: %s\n", getUserByID(user_data, USER_CAPACITY, email.receiver_id).email.TabWord);
    printf("| CC: %s\n", getUserByID(user_data, USER_CAPACITY, email.cc_id).email.TabWord);
    printf("| Timestamp: %s\n", dateTimeToString(email.timestamp));
    printf("[---------------------------------------------------------------------------------------]\n");
    printf("| %s\n", email.body.TabWord);
    printf("[---------------------------------------------------------------------------------------]\n");
    printf("\n");
}

// Konsep add sama unstarnya aing ga paham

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
        if (star.buffer[i].email_id == email_id && star.buffer[i].star){
            return 1;
        }
    }   
    return 0;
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