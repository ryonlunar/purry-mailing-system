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
void updateJadwalKesibukan(Matrix *J, int id_user){
    // Prekondisi: id_user valid (divalidasi dulu)
    Word input;
    int k=0;
    int chr = 0;
    int enter = 0;
    boolean invalidChar = false;
    inputLongCommand("Masukkan jadwal kesibukan Anda >> \n", &input);

    for (int m = 0; m < input.Length; m++){
        if (input.TabWord[m] == '\n'){
            enter++;
        } else if(input.TabWord[m] == '.' || input.TabWord[m] == '*'){
            chr++;
        } else if(input.TabWord[m] != ' '){
            invalidChar = true;
        }
    }

    if(chr != 168 || enter != 24 || invalidChar){
        printf("Jadwal kesibukan tidak valid!\n");
        return;
    }

    for (int i = 0; i < JAM; i++){
        for (int j = 0; j < HARI; j++){
            while (input.TabWord[k] == ' ' || input.TabWord[k] == '\n'){
                k++;
            }
            if(input.TabWord[k] == '.'){
                setElmtM(J, i, j, 0);
            }
            else if(input.TabWord[k] == '*'){
                setElmtM(J, i, j, 1);
            }
            k++;
        }
    }

    printf("Jadwal kesibukan berhasil diupdate\n");
}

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
    printf("1. tampilkan_jadwal - Tampilkan jadwal kesibukan\n");
    printf("2. ubah_jadwal - Update jadwal kesibukan\n");
    printf("3. tampilkan_semua - Tampilkan semua jadwal kesibukan\n");
    printf("4. kembali - Kembali ke menu utama\n");

    while(true){
        inputLongCommand(">> ", &input);
        parseCommandEmail(&input, command, email);
        lowerCase(command);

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
        } else if(strcompFILE("ubah_jadwal", command)){
            printf("Update jadwal kesibukan under progress..\n");
            updateJadwalKesibukan(&matrix_kesibukan[current_id-1], current_id);
        } else if (strcompFILE("tampilkan_semua", command)){
            printAllMatrixKesibukan();
        }
        else if(strcompFILE("kembali", command)){
            printf("Anda kembali ke menu utama\n");
            break;
        } else {
            printf("Perintah tidak ditemukan\n");
        }
    }

}

void printAllMatrixKesibukan(){
    for (int i = 0; i < n_user; i++){
        printf("User Id: %d\n", i+1);
        printf("User email: %s\n", user_data.contents[i].email.TabWord);
        displayJadwalKesibukan(matrix_kesibukan[i], i+1);printf("\n");
    }
}