#ifndef INBOX_H
#define INBOX_H

#include "boolean.h"
#include "prioqueue.h"  
#include "listdindraft.h"
#include "draftemail.h"
#include "datetime.h"

#define MAX_EMAILS 1000

/* ======= FUNGSI DAN PROSEDUR ======= */

void displayPageInbox(PrioQueue pq, int page);
/* Menampilkan halaman inbox berdasarkan page */

void displayPageStarred(ListDin star, int page);
/* Menampilkan halaman starred berdasarkan page */

void addStar(PrioQueue *Inbox, ListDin *Star, int id);
/* Menambahkan email ke daftar starred */

void unstar(PrioQueue *Inbox, ListDin *Star, int id);
/* Menghapus email dari daftar starred */

void deleteStar(ListDin *star, int idx);
/* Menghapus elemen ke-idx pada listdin untuk melakukan unstar*/

void processCommand(PrioQueue *Inbox, ListDin *Star, char *command);
/* Memproses input perintah dari user */

boolean isEmailInInbox(PrioQueue Inbox, int id);
/* Mengecek apakah email ada di daftar inbox */

int isEmailStarred(ListDin Star, int id);
/* Mengecek apakah email ada di daftar starred.
Jika ada akan mengembalikan indeks, jika tidak ada akan mengembalikan -1 */

#endif
