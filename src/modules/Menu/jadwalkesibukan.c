#include <stdio.h>
#include <stdlib.h>
#include "jadwalkesibukan.h"
#include "../ADT/boolean.h"
#include "../ADT/matrix.h"
#include "../ADT/user.h"

//how to run this file: gcc -I./ADT jadwalkesibukan.c ../ADT/matrix.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c

extern Matrix matrix_kesibukan[22];
extern int n_user;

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
            if(j == 0){
                printf(" %02d ", i);
            }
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

void displayJadwalKesibukanUser(Matrix J){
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
            if(j == 0){
                printf(" %02d ", i);
            }
            int status_sibuk = getElmtM(J, i, j);
            // printf("%d ", status_sibuk);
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

void jadwalKesibukanUI(User current_user){
    Word input;
    char command[NMax +1];
    char email[NMax +1];
    int id_user = -1;
    int current_id = charToInt(current_user.id.TabWord);

    inputLongCommand(">> ", &input);
    parseCommandEmail(&input, command, email);
    lowerCase(command);
    while(true){
        if(strcompFILE("tampilkan_jadwal", command)){
            Word email_word;
            cpyStringToWord(email, &email_word, false);
            id_user = getIDByEmail(user_data, n_user, email_word);
            if(isStringEmpty(email)){
                displayJadwalKesibukanUser(matrix_kesibukan[current_id-1]);
            }
            else if(id_user != -1){
                displayJadwalKesibukan(matrix_kesibukan[id_user-1], id_user);
            }
            else {
                printf("Email tidak ditemukan\n");
            }
        } else if(strcompFILE("update_jadwal", command)){
            printf("Update jadwal kesibukan under progress..\n");
        } else if(strcompFILE("kembali", command)){
            break;
        } else {
            printf("Perintah tidak ditemukan\n");
        }
    }

}