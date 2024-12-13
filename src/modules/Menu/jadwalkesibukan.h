/* File: jadwalkesibukan.h */

#ifndef JADWALKESIBUKAN_H
#define JADWALKESIBUKAN_H

#include "../ADT/boolean.h"
#include "../ADT/matrix.h"
#include "../ADT/user.h"
#include "../ADT/mesinkata.h"
#include "../ADT/listuserstatik.h"

#define MAX_USER 20
#define JAM 24
#define HARI 7

// Load jadwal kesibukan semua user
void loadJadwalKesibukan(Matrix *J, int n_user);

// Mengupdate jadwal kesibukan sesuai id user secara keseluruhan
// Meminta input matriks 24 x 7 dan menyimpan jadwal kesibukan
void updateJadwalKesibukan(Matrix *J, int id_user);

// Menampilkan jadwal kesibukan sesuai user
void displayJadwalKesibukan(Matrix J, int id_user);

void displayJadwalKesibukanUser(Matrix J, int current_id);

void jadwalKesibukanUI(User current_user);

void printAllMatrixKesibukan();

void printSchedule(char *email, int wordcount);

void parseMultipleEmails(char *email, int* ids, int count);

#endif
