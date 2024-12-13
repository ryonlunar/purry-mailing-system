#include <stdio.h>
#include <stdlib.h>
#include "jadwalkesibukan.h"
#include "../ADT/boolean.h"
#include "../ADT/matrix.h"
#include "../ADT/user.h"
#include "style.h"

//how to run this file: gcc -I./ADT jadwalkesibukan.c ../ADT/matrix.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c

extern Matrix matrix_kesibukan[22];
extern int n_user;

void printLogoJS() {
    char *logo = 
        "\n\n\n\n\n\n\n\n\n\n" 
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                         .,,,,,                                                                                                                                                                     \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                                         \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                                        \n"
        "                      ,,,,,,,,,,,,,,,,,,,,,,                                                                                                                                       (((((( ((/   ((    \n"
        "              ,,,,,,,                        ,,,,,,,,,                                                                                                                               ((   ((((*(((     \n"
        "                ,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,              (((((((((((((                                                    ((((((       /((((((                ((((   ((((     ((   (( (( ((   \n"
        "                 #####,,,,,,,,,,,,,,,,,,,,,,,#####              (((((    (((((  ((((    ((((   (((( (((  (((( ((( (((((    ((((( (((((((     ((((((((     (((((/            ((((                   \n"
        "                 ///(#######,,,,,,,,,,#########///              (((((    (((((  ((((    ((((   ((((((((  ((((((((  ((((    ((((  (((( (((   (((((((((  ((((( (((((   ((((   ((((                   \n"
        "                 ///////###################///////              (((((((((((((   ((((    ((((   ((((      ((((       ((((  ((((   ((((  ((( (((( (((((      (((((((   ((((   ((((                   \n"
        "          #######///////////###########///////////              (((((           ((((    ((((   ((((      ((((        ((((((((    ((((   ((((((  (((((  ((((.  ((((   ((((   ((((                   \n"
        "         #(((((((///////////(##########///////////              (((((           ((((((((((((   ((((      ((((         ((((((     ((((    ((((   (((((  ((((  (((((   ((((   ((((                   \n"
        "           ######/////////###############/////////              (((((              (((  ((((   ((((      ((((          ((((      ((((           (((((    ((((  (((   ((((   ((((                   \n"
        "            (((((//////#####################//////                                                                  ((((((                                                                                     \n"
        "              ###///(##########################///                                                                                                                                                            \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "                                                                                                                                                                                                    \n"
        "\n\n\n\n\n\n\n\n\n\n" ;
    printf("%s\n", logo);
}

void printBorderLineJS(const char * cornerLeft, const char * cornerRight, const char * lineChar, int width) {
    printf(BOLD BRIGHT_BLUE "%s", cornerLeft); // Left corner
    for (int i = 0; i < width; i++) {
        printf("%s", lineChar); // Line character
    }
    printf("%s\n" RESET, cornerRight); // Right corner
}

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
    inputLongCommand("Masukkan jadwal kesibukan Anda >> \n", &input);

    for (int m = 0; m < input.Length; m++){
        if (input.TabWord[m] == '\n'){
            enter++;
        } else if(input.TabWord[m] == '.' || input.TabWord[m] == '*'){
            chr++;
        } else if(input.TabWord[m] == ' '){
            continue;
        } else {
            printf("Jadwal kesibukan tidak valid!\n");
            return;
        }
    }

    if(chr != 168 || enter != 23){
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
    Word currEmail = getEmailByID(user_data, n_user, id_user);
    
    printf("Berikut jadwal kesibukan " BG_BRIGHT_GREEN BOLD BLU"%s"RESET ":\n", currEmail.TabWord);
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

void displayJadwalKesibukanUser(Matrix J, int current_id){
    // Prekondisi: id_user valid (divalidasi dulu)
    Word currEmail = getEmailByID(user_data, n_user, current_id);
    
    printf("Berikut jadwal kesibukan " BG_BRIGHT_GREEN BOLD BLU"%s"RESET ":\n", currEmail.TabWord);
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

void showMainMenuJS() {
    const char *menuItems[] = {
        "tampilkan_jadwal <email>                     - Tampilkan jadwal kesibukan dari email",
        "tampilkan_jadwal                             - Tampilkan jadwal kesibukan current user",
        "ubah_jadwal                                  - Update jadwal kesibukan",
        "tampilkan_semua                              - Tampilkan semua jadwal kesibukan",
        "kembali                                      - Kembali ke menu utama",
        "schedule <email-1> <email-2> ... <email-n>   - Kembali ke menu utama"
    };
    const int menuLength = sizeof(menuItems) / sizeof(menuItems[0]);

    // Determine the maximum content width dynamically
    int maxContentWidth = 0;
    for (int i = 0; i < menuLength; i++) {
        int length = getStringLength(menuItems[i]);
        if (length > maxContentWidth) {
            maxContentWidth = length;
        }
    }
    // maxContentWidth++;

    // Add padding for borders
    int totalWidth = maxContentWidth + 4;

    // Print the border and title
    printBorderLineJS("╔", "╗", "═", totalWidth);
    printf(BOLD BRIGHT_BLUE "║ " RESET "%-*s" BOLD BRIGHT_BLUE "   ║\n" RESET, maxContentWidth, "PurryMail Main Menu");
    printBorderLineJS("╠", "╣", "═", totalWidth);

    // Print the menu items
    for (int i = 0; i < menuLength; i++) {
        printf(BOLD BRIGHT_BLUE "║ " RESET "%-*s" BOLD BRIGHT_BLUE "   ║\n" RESET, maxContentWidth, menuItems[i]);
    }
    // Print the bottom border
    printBorderLineJS("╚", "╝", "═", totalWidth);

    // Instruction text
    printf("\nMasukkan perintah sesuai nama (contoh: 'tampilkan_jadwal;')\n");
}

void jadwalKesibukanUI(User current_user){
    Word input;
    char command[NMax +1];
    char email[NMax +1];
    int id_user = -1;
    int current_id = charToInt(current_user.id.TabWord);

    while(true){
        int wordcount;
        printf(BOLD BRIGHT_MAGENTA"\n\n\nKetik 'help;' untuk melihat menu bantuan\n"RESET);
        inputLongCommandCountWord(BOLD BRIGHT_BLUE">> [JS] "RESET, &input, &wordcount);

        printf(CLEAR_SCREEN);
        printLogoJS();

        parseCommandEmail(&input, command, email);
        lowerCase(command);

        if(strcompFILE("tampilkan_jadwal", command)){
            Word email_word;
            cpyStringToWord(email, &email_word, false);
            id_user = getIDByEmail(user_data, n_user, email_word);
            if(isStringEmpty(email)){
                displayJadwalKesibukanUser(matrix_kesibukan[current_id-1], current_id);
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
        else if (strcompFILE("help", command)){
            showMainMenuJS();
        }
        else if(strcompFILE("kembali", command)){
            printf("Anda kembali ke menu utama\n");
            break;
        }
        else if(strcompFILE("schedule", command)){
            printSchedule(email, wordcount);
        }else {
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

void printSchedule(char *email, int wordcount){
    Matrix temp;
    createMatrix(24,7,&temp);
    if(wordcount-1 < 2){
        printf("Schedule minimal harus ada 2 pengguna\n");
        return;
    }
    if(wordcount-1 > n_user){
        printf("Jumlah pengguna melebihi jumlah user yang terdaftar\n");
        return;
    }
    int ids[wordcount-1];
    parseMultipleEmails(email, ids, wordcount-1);
    copyMatrix(matrix_kesibukan[ids[0]-1], &temp);
    for (int i = 1; i < wordcount-1; i++){
        int k, j;
        for (k = 0; k < 24; k++){
            for (j = 0; j < 7; j++){
                ELMT_M(temp, k, j) |= ELMT_M(matrix_kesibukan[ids[i]-1], k, j);
            }
        }
    }

    for (int i = 0; i < 17; i++) {
        printf("-");
    }
    printf("\n");

    printf("Berikut jadwal kesibukan " BG_BRIGHT_GREEN BOLD BLU"~ %s ~"RESET ":\n", email);
    // kolom hari
    printf("   S S R K J S M\n");
    
    // tabel jadwal kesibukan
    for (int i = 0; i < JAM; i++){
        for (int j = 0; j < HARI; j++){
            if(j == 0){
                printf(" %02d ", i);
            }
            int status_sibuk = getElmtM(temp, i, j);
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
    
    for (int j = 0; j < HARI; j++){
        switch(j){
            case(0):
                printf("\nSenin:\n");
                break;
            case(1):
                printf("\nSelasa:\n");
                break;
            case(2):
                printf("\nRabu:\n");
                break;
            case(3):
                printf("\nKamis:\n");
                break;
            case(4):
                printf("\nJumat:\n");
                break;
            case(5):
                printf("\nSabtu:\n");
                break;
            case(6):
                printf("\nMinggu:\n");
                break;
        }
        boolean start = true;
        boolean end = false;
        for (int i = 0; i < JAM; i++){
            if(start && getElmtM(temp, i, j) == 0){
                if(i < 10){
                    printf("- 0%d:00 ", i);
                }
                else{
                    printf("- %d:00 ", i);
                }
                start = false;
                end = true;
            }
            else if(end && getElmtM(temp, i, j) == 1){
                if(i < 10){
                    printf("- 0%d:00 ", i);
                }
                else{
                    printf("- %d:00 ", i);
                }
                end = false;
                start = true;
                printf("\n");
            }
            else if(end && i == 23 && getElmtM(temp, i, j) == 1){
                if(i < 10){
                    printf("- 0%d:00 ", i);
                }
                else{
                    printf("- %d:00 ", i);
                }
                end = false;
                start = true;
                printf("\n");
            }
                
        }
        printf("\n");
    }
    
}

void parseMultipleEmails(char *email, int* ids, int count){
    int i = 0;
    int j = 0;
    int k = 0;
    char email_temp[999];
    Word email_parse;
    while (email[i] != '\0'){
        if (email[i] == ' ' || email[i+1] == '\0'){
            if(email[i+1] == '\0'){
                email_temp[j] = email[i];
                j++;
            }
            email_temp[j] = '\0';
            // printf("email_temp: %s\n", email_temp);
            j = 0;
            customStrcpy(email_parse.TabWord, email_temp);
            int id = getIDByEmail(user_data, n_user, email_parse);
            ids[k] = id; 
            k++;
        }
        else{
            email_temp[j] = email[i];
            j++;
        }
        i++;
    }
}