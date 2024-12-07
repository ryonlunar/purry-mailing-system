#ifndef INBOX_H
#define INBOX_H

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

#define MAX_EMAILS 1000

extern int isRunning;
extern int n_pagination;
extern int n_draft_email;
extern ListDin draft_email_data; 

extern isRunning;

/* ======= FUNGSI DAN PROSEDUR ======= */

void mainInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star);
/* Memproses Inbox Utama. Fungsi ini yang akan dipanggil di main */

void openInbox(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star);
/* Memproses input perintah dari user */

void openStarred(User user, ListStatik daftar_user, int n_user, PrioQueue *inbox, ListDin *star);
/* Memproses input perintah dari user */

void displayPageInbox(User user, PrioQueue inbox, int page);
/* Menampilkan halaman inbox berdasarkan page */

void displayPageStarred(User user, PrioQueue inbox, ListDin star, int page);
/* Menampilkan halaman starred berdasarkan page */

void addStar(ListDin *star, DraftEmail email);
void addStar(ListDin *star, DraftEmail email);
/* Menambahkan email ke daftar starred */

void unstar(ListDin *star, DraftEmail email);
/* Menghapus email dari daftar starred */

int isEmailInInbox(PrioQueue inbox, int email_id);
/* Mengecek apakah email ada di daftar inbox */

int isEmailStarred(ListDin star, int email_id);
int isEmailStarred(ListDin star, int email_id);
/* Mengecek apakah email ada di daftar starred.
Jika ada akan mengembalikan indeks, jika tidak ada akan mengembalikan -1 */

int getEmailId(Word currentWord);
/* Mengambil ID email dari kata "EMAILXXX"*/

void bacaPesanDisplay(DraftEmail email);
/* Menampilkan pesan email */

#endif
