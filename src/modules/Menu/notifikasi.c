#include <stdio.h>
#include <stdlib.h>
#include "notifikasi.h"
#include "../ADT/boolean.h"
#include "../ADT/prioqueue.h"
#include "../ADT/datetime.h"
#include "../ADT/mesinkata.h"
#include "../ADT/listdindraft.h"
#include "../ADT/draftemail.h"
#include "../ADT/user.h"
#include "statuskepentingan.h"

void notifikasi(PrioQueue email_masuk, ListDin email_data){
    PrioQueue notif_biasa, notif_penting;
    CreatePrioQueue(&notif_biasa);
    CreatePrioQueue(&notif_penting);

    StatusKepentingan S;
    initStatusKepentingan(&S);
    updateStatusKepentingan(&S, email_data);

    if (isEmptyPQ(email_masuk)){
        printf("Tidak ada notifikasi.\n");
    }
    else {
        // Memfilter email masuk yang belum dibaca berdasarkan tingkat kepentingan
        DraftEmail email;
        printf("Notifikasi:\n");
        while (!isEmptyPQ(email_masuk)){
            dequeuePQ(&email_masuk, &email);
            if (email.status_penerima == false || email.status_cc == false){
                if (getStatusKepentingan(S, email.sender_id, email.receiver_id) > MAX_IMPORTANCE || getStatusKepentingan(S, email.sender_id, email.cc_id) > MAX_IMPORTANCE){
                    enqueueAscPQ(&notif_penting, email);
                }
                else {
                    enqueueAscPQ(&notif_biasa, email);
                }
            }
        }
        // Menampilkan notifikasi
        while (!isEmptyPQ(notif_penting)){
            dequeuePQ(&notif_penting, &email);
            printDateTime(email.timestamp);
            printf(" [IMPORTANT] ");
            printWordFILE(email.subject);
            printf("\n");
        }
        while (!isEmptyPQ(notif_biasa)){
            dequeuePQ(&notif_biasa, &email);
            printDateTime(email.timestamp);
            printf(" ");
            printWordFILE(email.subject);
            printf("\n");
        }
    }
}

PrioQueue filterEmailMasuk(PrioQueue email_masuk, ListDin email_data, User current_user){
    PrioQueue email_not_read;
    CreatePrioQueue(&email_not_read);

    for (int i = 0; i < listLengthDin(email_data); i++){
        if (((ELMTDin(email_data, i).status_penerima == false) && 
            (ELMTDin(email_data, i).receiver_id == charToInt(current_user.id.TabWord))) || (
            (ELMTDin(email_data, i).status_cc == false) && 
            (ELMTDin(email_data, i).cc_id == charToInt(current_user.id.TabWord))))
        {
            enqueueAscPQ(&email_not_read, ELMTDin(email_data, i));
        }
    }
    
    return email_not_read;
}


