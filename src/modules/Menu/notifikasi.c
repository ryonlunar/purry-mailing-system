#include <stdio.h>
#include <stdlib.h>
#include "notifikasi.h"

void notifikasi(PrioQueue email_masuk, ListDin email_data){
    PrioQueue notif_biasa, notif_penting;
    CreatePrioQueue(&notif_biasa);
    CreatePrioQueue(&notif_penting);

    StatusKepentingan S;
    initStatusKepentingan(&S);
    updateStatusKepentingan(&S, email_data);

    // Memfilter email masuk yang belum dibaca berdasarkan tingkat kepentingan
    if (isEmpty(email_masuk)){
        printf("Tidak ada notifikasi.\n");
    }
    else {
        while (!isEmpty(email_masuk)){
            DraftEmail email;
            dequeue(&email_masuk, &email);
            if (email.status_penerima == false || email.status_cc == false){
                if (getStatusKepentingan(S, email.sender_id, email.receiver_id) > MAX_IMPORTANCE || getStatusKepentingan(S, email.sender_id, email.cc_id) > MAX_IMPORTANCE){
                    enqueue(&notif_penting, email);
                }
                else {
                    enqueue(&notif_biasa, email);
                }
            }
        }
    }

    // Menampilkan notifikasi 
    
}
