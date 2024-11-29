#ifndef INBOX_H
#define INBOX_H

#include "boolean.h"
#include "prioqueue.h"  
#include "listdindraft.h"
#include "draftemail.h"
#include "datetime.h"

#define MAX_EMAILS 1000

extern isRunning;

/* ======= FUNGSI DAN PROSEDUR ======= */

void mainInbox(PrioQueue *inbox, ListDin *star);
/* Memproses Inbox Utama. Fungsi ini yang akan dipanggil di main */

void openInbox(PrioQueue *inbox, ListDin *star);
/* Memproses input perintah dari user */

void openStarred(PrioQueue *inbox, ListDin *star);
/* Memproses input perintah dari user */

void displayPageInbox(PrioQueue inbox, int page);
/* Menampilkan halaman inbox berdasarkan page */

void displayPageStarred(ListDin star, int page);
/* Menampilkan halaman starred berdasarkan page */

void addStar(ListDin *star, DraftEmail email);
/* Menambahkan email ke daftar starred */

void unstar(ListDin *star, DraftEmail *email);
/* Menghapus email dari daftar starred */

boolean isEmailInInbox(PrioQueue inbox, int email_id);
/* Mengecek apakah email ada di daftar inbox */

int isEmailStarred(ListDin star, int email_id);
/* Mengecek apakah email ada di daftar starred.
Jika ada akan mengembalikan indeks, jika tidak ada akan mengembalikan -1 */

#endif
