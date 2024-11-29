/* File: statuskepentingan.h */

#ifndef STATUSKEPENTINGAN_H
#define STATUSKEPENTINGAN_H

#include <stdio.h>
#include <stdlib.h>
#include "../ADT/boolean.h"
#include "../ADT/matrix.h"
#include "../ADT/mesinkata.h"
#include "../ADT/listdindraft.h"

#define MAX_USER 20

typedef struct {
    Matrix matrix;
    int n_user;
} StatusKepentingan;
// Elemen matriks StatusKepentingan yang terdefinisi adalah berukuran n_user x n_user di "ujung kiri" memori 

#define MATRIX(S) (S).matrix
#define N_USER(S) (S).n_user

void initStatusKepentingan(StatusKepentingan *status_kepentingan);
/* Inisialisasi matriks status kepentingan dengan mengisi semua elemen matriks dengan 0 */

int getStatusKepentingan(StatusKepentingan status_kepentingan, int id_pengirim, int id_penerima);
/* Mengembalikan tingkat kepentingan antara pengirim dan penerima */

void tambahKepentingan(StatusKepentingan *status_kepentingan, int id_pengirim, int id_penerima);
/* Menambahkan status kepentingan pengirim terhadap penerima sebanyak 1`*/

void updateStatusKepentingan(StatusKepentingan *status_kepentingan, ListDin email_data);
/* Mengupdate status kepentingan berdasarkan data email yang dikirim dari user */

void updateStatusKepentingan(StatusKepentingan *status_kepentingan, ListDin email_data);
/* Mengupdate status kepentingan berdasarkan data email yang dikirim dari user */

void displayStatusKepentingan(StatusKepentingan status_kepentingan, int n_user);
/* Menampilkan status kepentingan sesuai dengan banyak user */
/* Matriks status kepentingan yang ditampilkan berukuran n_user x n_user */

#endif