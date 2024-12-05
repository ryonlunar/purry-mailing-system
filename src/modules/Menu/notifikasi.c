#include <stdio.h>
#include <stdlib.h>
#include "notifikasi.h"
#include "../ADT/boolean.h"
#include "../ADT/prioqueue.h"
#include "../ADT/datetime.h"
#include "../ADT/mesinkata.h"
#include "../ADT/listdindraft.h"
#include "../ADT/draftemail.h"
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
