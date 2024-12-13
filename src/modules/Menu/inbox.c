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
#include "style.h"

int isRunning = 1;

void mainInbox(User user, ListStatik daftar_user, int n_user, ListDin *star){
    Word input;
    isRunning = 1;
    printf("\n|----------------------       Selamat datang di Daftar Inbox       ----------------------|\n");
    while (isRunning){
        PrioQueue starred_inbox;
        CreatePrioQueue(&starred_inbox);
        for(int i = 0; i < n_draft_email; i++){
            if(star->buffer[i].star && (star->buffer[i].receiver_id == charToInt(user.id.TabWord) || star->buffer[i].cc_id == charToInt(user.id.TabWord))){
                enqueueDescPQ(&starred_inbox, star->buffer[i]);
            }
        }
        PrioQueue daftar_inbox;
        CreatePrioQueue(&daftar_inbox);
        for(int i = 0; i < n_draft_email; i++){
            if (draft_email_data.buffer[i].receiver_id == charToInt(user.id.TabWord) || draft_email_data.buffer[i].cc_id == charToInt(user.id.TabWord)){
                enqueueDescPQ(&daftar_inbox, draft_email_data.buffer[i]);
            }
        }

        if (isRunning){
            printf(BOLD MAG"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
            inputLongCommand(BOLD MAG">> [~] > [IB] "RESET, &input);
        }

        lowerCase(input.TabWord);

        if (strcompFILE("daftar_inbox", input.TabWord)){
            openInbox(user,daftar_user,n_user,&daftar_inbox,star);
        } else if (strcompFILE("daftar_starred", input.TabWord)){
            openStarred(user,daftar_user,n_user, &starred_inbox,star);
        } else if (strcompFILE("keluar", input.TabWord)){
            isRunning = 0;
        } else if (strcompFILE("help", input.TabWord)){
            showInboxHelp();
        } else {
            printf("Input tidak valid. Silakan coba lagi\n");
            printf("Tekan 'KELUAR' untuk keluar dari Daftar Inbox\n");
            printf("Tekan 'HELP' untuk melihat menu bantuan\n");
        }
    }
    printf("|----------------------       Anda keluar dari Daftar Inbox       ----------------------|\n");
}

void openInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star){
    Word input;
    char command[NMax + 1];
    char parameter[NMax + 1];
    int email_id = -1;

    int page = 1;
    int totalpage = lengthPQ(*inbox)/n_pagination;
    if (lengthPQ(*inbox)%n_pagination != 0){
        totalpage += 1;
    }
    displayPageInbox(user,*inbox,page);

    while(isRunning){
        printf(BOLD MAG"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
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
            } else {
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
            } else {
                displayPageInbox(user,*inbox,page);
            }
        } else if (strcompFILE("baca_pesan", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    bacaPesanDisplay(inbox->buffer[isEmailInInbox(*inbox,email_id)], user);
                    int user_id = charToInt(user.id.TabWord);

                    if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].receiver_id){ //update status penerima
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_penerima = true;
                        setReadStatusPenerima(star, email_id, true);

                    } else if (user_id == inbox->buffer[isEmailInInbox(*inbox,email_id)].cc_id){ //update status cc
                        inbox->buffer[isEmailInInbox(*inbox,email_id)].status_cc = true;
                        setReadStatusCC(star, email_id, true);
                    }

                } else {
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
                        // printf("apakah email star: %d\n", isEmailStarred(*star,email_id));
                        printf("EMAIL%03d berhasil dipindahkan ke STARRED.\n", email_id);
                    }
                } else {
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
                    // printf("apakah email star: %d\n", isEmailStarred(*star,email_id));
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("dekripsi", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    dekripsi(&inbox->buffer[isEmailInInbox(*inbox,email_id)].body);
                    bacaPesanDisplay(inbox->buffer[isEmailInInbox(*inbox,email_id)], user);
                } else {
                    printf("Email%03d tidak ada di Daftar Inbox.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("daftar_inbox", input.TabWord)){
            page = 1;
            displayPageInbox(user,*inbox,page);
        } else if (strcompFILE("balas_pesan", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    balasPesan(user, daftar_user, n_user, &n_draft_email, inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    break;
                } else {
                    printf("Email%03d tidak ada untuk di balas.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } 
        else if (strcompFILE("help", input.TabWord)){
            showDraftInboxHelp();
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
    int totalpagestar = lengthPQ(*inbox)/n_pagination;
    if (lengthPQ(*inbox)%n_pagination != 0){
        totalpagestar += 1;
    }

    displayPageStarred(user,*inbox,*star,pagestar);

    while(isRunning){
        printf(BOLD MAG"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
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
            } else {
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
            } else {
                displayPageStarred(user,*inbox,*star,pagestar);
            }
        } else if (strcompFILE("baca_pesan", command)) {
            if (email_id != -1){
                if (isEmailStarred(*star,email_id) != -1){
                    bacaPesanDisplay(inbox->buffer[isEmailInInbox(*inbox,email_id)], user);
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
                        return;
                    }
                } else {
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
                    // printf("apakah ini star: %d\n", isEmailStarred(*star,email_id));
                    printf("EMAIL%03d berhasil dihapus dari daftar STARRED.\n", email_id);
                    return;
                } else {
                    printf("EMAIL%03d tidak berada di daftar STARRED.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        } else if (strcompFILE("daftar_starred", input.TabWord)){
            pagestar = 1;
            displayPageStarred(user,*inbox,*star,pagestar);
        } 
        else if (strcompFILE("balas_pesan", command)){
            if (email_id != -1){
                if (isEmailInInbox(*inbox,email_id) != -1){
                    balasPesan(user, daftar_user, n_user, &n_draft_email, inbox->buffer[isEmailInInbox(*inbox,email_id)]);
                    break;
                } else {
                    printf("Email%03d tidak ada untuk di balas.\n", email_id);
                }
            } else {
                printf("Input tidak sesuai. Silakan coba lagi\n");
            }
        }
        else if (strcompFILE("help", input.TabWord)){
            showInboxStarredHelp();
        } 
        else if (strcompFILE("kembali", input.TabWord)){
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
        
        int i = page*n_pagination - n_pagination;
        int totalpage = lengthPQ(inbox)/n_pagination;
        if (lengthPQ(inbox)%n_pagination != 0){
            totalpage += 1;
        }

        while (i<page*n_pagination && i != lengthPQ(inbox)){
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
        
        int i = page*n_pagination - n_pagination;
        int totalpage = lengthPQ(inbox)/n_pagination;
        if (lengthPQ(inbox)%n_pagination != 0){
            totalpage += 1;
        }

        while (i<page*n_pagination && i != lengthPQ(inbox)){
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

void bacaPesanDisplay(DraftEmail email, User current_user){
    Tree reply_tree;
    reply_tree = *createTree();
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
    replyTo(current_user, &draft_email_data, user_data, &reply_tree, email.email_id);
    printf("\n[ %s ]\n", email.subject.TabWord);
    printf("[---------------------------------------------------------------------------------------]\n");
    printf(" %s\n", email.body.TabWord);
    printf("[---------------------------------------------------------------------------------------]\n");
    printf("\n");

    freeTree(reply_tree.root);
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
        }
        i++;
    }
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

void balasPesan(User user, ListStatik daftar_user, int n_user, int *n_draft_email, DraftEmail email){

    Stack current_email_draft;
    CreateEmpty(&current_email_draft);
    char subject_ancestor[999];
    Word subject_ancestor_word;

    Stack undoRedo;
    CreateEmpty(&undoRedo);

    DraftEmail temp;

    Tree reply_tree;
    Word word_reply;
    int depth = getReplyDepth(&reply_tree, email.email_id, &draft_email_data, subject_ancestor);
    char reply_prefix[10];

    sprintf(reply_prefix, "Re[%d]: ", depth);
    cpyStringToWord(subject_ancestor , &subject_ancestor_word, false);
    cpyStringToWord(reply_prefix, &word_reply, false);

    createEmptyDraftEmail(&temp);
    printf(BOLD CYN"Anda akan membalas EMAIL%03d\n" RESET, email.email_id);
    printf(BLINK "Silahkan input buat_draft untuk membuat draft email Anda\n" RESET);

    while(1){
        inputCommand(BOLD CYN">> [~] > [DE] "RESET,&currentWord);

        lowerCase(currentWord.TabWord);

        if(strcomp("buat_draft", currentWord.TabWord, currentWord.Length)){


            DraftEmail newestDraft;
            createEmptyDraftEmail(&newestDraft);
 
            printf("Email Penerima: %s\n", getUserByID(user_data, USER_CAPACITY,draft_email_data.buffer[email.email_id-1].sender_id).email.TabWord);
            newestDraft.receiver_id = draft_email_data.buffer[email.email_id-1].sender_id;

            inputCommand("Masukkan Penerima CC: ",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            // inputLongCommand("Masukkan Subjek: ",&currentWord);
            Word subject_word = concatWords(word_reply, subject_ancestor_word);
            printf("Subjek : %s\n",subject_word.TabWord);
            copyWordwWordFILE(&newestDraft.subject,&subject_word);

            inputLongCommand("Masukkan Body: \n",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            newestDraft.reply_to = email.email_id;

            if(!checkBalasPesan(newestDraft.receiver_id, newestDraft.cc_id, newestDraft.subject.TabWord, newestDraft.body.TabWord)){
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

            printf("Email Penerima: %s\n", getUserByID(user_data, USER_CAPACITY,draft_email_data.buffer[email.email_id-1].sender_id).email.TabWord);
            newestDraft.receiver_id = draft_email_data.buffer[email.email_id-1].sender_id;

            inputCommand("Masukkan Penerima CC: ",&currentWord);
            newestDraft.cc_id = getIDByEmail(daftar_user, n_user, currentWord);

            Word subject_word = concatWords(word_reply, subject_ancestor_word);
            printf("Subjek : %s\n",subject_word.TabWord);
            copyWordwWordFILE(&newestDraft.subject,&subject_word);

            inputLongCommand("Masukkan Body: \n",&currentWord);
            copyWordwWordFILE(&newestDraft.body, &currentWord);

            newestDraft.reply_to = email.email_id;

            if(!checkBalasPesan(newestDraft.receiver_id, newestDraft.cc_id, newestDraft.subject.TabWord, newestDraft.body.TabWord)){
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
            break;

        }else if(strcomp("lihat_draft", currentWord.TabWord, currentWord.Length)){
            if(IsEmpty(current_email_draft)){
                printf("Tidak ada draft email yang bisa dilihat\n\n");
                continue;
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
        
        } else if(strcomp("help", currentWord.TabWord, currentWord.Length)){
            showBalasPesanHelp();
        } else if(strcomp("selesai", currentWord.TabWord, currentWord.Length)){
            printf("Anda akan keluar dari menu draft\n");
            break;
        } else {
            printf("Command tidak valid.\n");
            printf("ketik tombol 'selesai' atau 'batal' untuk keluar dari menu draft\n");
        }
    }

}

boolean checkBalasPesan(int id_penerima, int id_cc, char * subject, char * body){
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

void showInboxHelp() {
    const char *menuItems[] = {
        "daftar_inbox           - Menampilkan daftar email yang ada di inbox",
        "daftar_starred         - Menampilkan daftar email yang ada di starred",
        "keluar                 - Keluar dari menu inbox",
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
    printBorderLineColor("╔", "╗", "═", totalWidth, BOLD MAG);
    printf(BOLD MAG "║ " RESET "%-*s" BOLD MAG "   ║\n" RESET, maxContentWidth, "Help Inbox Menu");
    printBorderLineColor("╠", "╣", "═", totalWidth, BOLD MAG);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(BOLD MAG "║ " RESET "%-*s" BOLD MAG "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLineColor("╚", "╝", "═", totalWidth, BOLD MAG);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'daftar_inbox;')\n");
}

void showDraftInboxHelp() {
    const char *menuItems[] = {
        "daftar_inbox           - Menampilkan daftar draft email yang ada di inbox",
        "star <email>           - Menandai email dengan ID EMAILXXX sebagai starred",
        "unstar <email>         - Menghapus tanda starred pada email dengan ID EMAILXXX",
        "baca_pesan <email>     - Membaca email dengan ID EMAILXXX",
        "balas_pesan <email>    - Membalas email dengan ID EMAILXXX",
        "lanjut                 - Menuju ke page setelahya",
        "sebelum                - Menuju ke page sebelumnya",
        "kembali                - Kembali ke menu sebelumnya",
        "dekripsi <email>       - Dekripsi email dengan ID EMAILXXX",
        "keluar                 - Kembali ke main menu",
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
    printBorderLineColor("╔", "╗", "═", totalWidth, BOLD MAG);
    printf(BOLD MAG "║ " RESET "%-*s" BOLD MAG "   ║\n" RESET, maxContentWidth, "Help Inbox Menu");
    printBorderLineColor("╠", "╣", "═", totalWidth, BOLD MAG);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(BOLD MAG "║ " RESET "%-*s" BOLD MAG "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLineColor("╚", "╝", "═", totalWidth, BOLD MAG);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'daftar_inbox;')\n");
}

void showInboxStarredHelp() {
    const char *menuItems[] = {
        "daftar_inbox           - Menampilkan daftar draft email yang ada di inbox",
        "star <email>           - Menandai email dengan ID EMAILXXX sebagai starred",
        "unstar <email>         - Menghapus tanda starred pada email dengan ID EMAILXXX",
        "baca_pesan <email>     - Membaca email dengan ID EMAILXXX",
        "balas_pesan <email>    - Membalas email dengan ID EMAILXXX",
        "lanjut                 - Menuju ke page setelahya",
        "sebelum                - Menuju ke page sebelumnya",
        "kembali                - Kembali ke menu sebelumnya",
        "dekripsi <email>       - Dekripsi email dengan ID EMAILXXX",
        "keluar                 - Kembali ke main menu"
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
    printBorderLineColor("╔", "╗", "═", totalWidth, YEL);
    printf(YEL "║ " RESET "%-*s" YEL "   ║\n" RESET, maxContentWidth, "Help Inbox Menu");
    printBorderLineColor("╠", "╣", "═", totalWidth, YEL);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(YEL "║ " RESET "%-*s" YEL "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLineColor("╚", "╝", "═", totalWidth, YEL);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'daftar_inbox;')\n");
}

void showBalasPesanHelp() {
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