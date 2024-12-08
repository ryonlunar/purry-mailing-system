/* FIle: notifikasi.h */

#ifndef NOTIFIKASI_H
#define NOTIFIKASI_H

#include <stdio.h>
#include <stdlib.h>
#include "../ADT/boolean.h"
#include "../ADT/prioqueue.h"
#include "../ADT/datetime.h"
#include "../ADT/mesinkata.h"
#include "../ADT/listdindraft.h"
#include "../ADT/draftemail.h"
#include "../ADT/user.h"
#include "statuskepentingan.h"

#define MAX_IMPORTANCE 10

void notifikasi(PrioQueue email_masuk, ListDin email_data);
/* Membuat Prioqueue notif_penting dan notif_biasa berisi email masuk yang belum dibaca oleh user berdasarkan tingkat kepentingan dan 
   menampilkan notifikasi sesuai prioritas yakni dari penting kemudian yang tidak penting terurut berdasarkan waktu */

PrioQueue filterEmailMasuk(PrioQueue email_masuk, ListDin email_data, User current_user);

#endif