#include <stdio.h>
#include <stdlib.h>
#include "jadwalkesibukan.h"
#include "../ADT/boolean.h"
#include "../ADT/matrix.h"
#include "../ADT/user.h"

// Load jadwal kesibukan semua user
void loadJadwalKesibukan(Matrix *J, int n_user);

// Mengupdate jadwal kesibukan sesuai id user secara keseluruhan
// Meminta input matriks 24 x 7 dan menyimpan jadwal kesibukan
void updateJadwalKesibukan(Matrix *J, int id_user);

// Menampilkan jadwal kesibukan sesuai id user
void displayJadwalKesibukan(Matrix J, int id_user){
    // Prekondisi: id_user valid (divalidasi dulu)

    printf("Berikut jadwal kesibukan:\n");
    // batas
    for (int i = 0; i < 17; i++) {
        printf("-");
    }
    printf("\n");

    // kolom hari
    printf("   S S R K J S M\n");

    // tabel jadwal kesibukan
    for (int i = 0; i < JAM; i++){
        for (int j = 0; j < HARI; j++){
            printf(" %02d ", i);
            int status_sibuk = getElmtM(J, i, j);
            if (status_sibuk == 0){
                printf(". ");
            }
            else{
                printf("* ");
            }
        }
        printf("\n");
    }

    // batas
    for (int i = 0; i < 17; i++) {
        printf("-");
    }
    printf("\n");
}