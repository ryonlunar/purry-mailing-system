#include "load.h"
// #include "string.h"
int n_draft_email;
int n_user;
int n_pagination;
int n_min_important;
char specific_config_path[2000];

// how to run this file: gcc -I./ADT load.c ../ADT/draftemail.c ../ADT/listdindraft.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c 

void loadUI(){
    Word input;
    char path[2000];
    boolean valid = false;
    printf("Loading...\n");
    // printf("Selamat Datang di PurryMail!\n\n");
    while(!valid){
        cpyStringToWord(" ", &input, false);
        printf("Masukkan folder konfigurasi untuk dimuat: ");
        STARTWORD();
        while (!EndWord)
        {
            cpyStringToWord(currentWord.TabWord, &input, false);
            ADVWORD();
        }

        if(checkConfigFolder(input, path)) {
            valid = true;
            customStrcpy(specific_config_path, path);
            loadData(path);
        } 
        else {
            ADV();
        }
        // printf("file path : %s\n", path);
    }
    ADV();
}

void loadData(char * path){

    CreateListDin(&draft_email_data, 100);
    CreateListStatik(&user_data);

    readDraftEmailCFG(&n_draft_email, &draft_email_data, path);
    readUserCFG(&user_data, &n_user, path);
    readUmumCFG(path, &n_min_important, &n_pagination);
    readMatrixCFG(n_user, matrix_kesibukan, path);

    
    printf("Anda akan melakukan pemuatan dari: ");
    printf("%s\n", path);
    
    printf("Mohon tunggu...\n");
    printf("1...\n");
    printf("2...\n");
    printf("3...\n");
    printf("Pemuatan selesai!\n");

    // For debugging
    // printf("Data Seluruh User:\n");
    // printList(user_data);
    // printf("\n");
    // printf("Data Seluruh Draft Email:\n");
    // for(int i = 0; i < n_draft_email; i++){
    //     printDraftEmail(draft_email_data.buffer[i]);printf("\n");
    // }
    // printf("pagination : %d", n_pagination);
    // printf("min important : %d", n_min_important);
}

int checkConfigFolder(Word word, char *path){
    char* base_path = "config/"; // Base path
    char full_path[2000]; // Full path
    struct stat path_stat;
    if(strcomp(word.TabWord, " ", 1)){
        customStrcpy(full_path, base_path);
        printf("Folder konfigurasi tidak ditemukan. Silahkan type default jika tidak memiliki draft sebelumnya\n");
        return 0;
    }
    else{
        snprintf(full_path, sizeof(full_path), "%s%s", base_path, word.TabWord);
        // printf("Full path: %s\n", full_path);
        customStrcpy(path, full_path);
        // strcpy(path, full_path);
    }
    // printf("Full path: %s\n", full_path);
    if (stat(full_path, &path_stat) == -1){
        printf("Folder konfigurasi tidak ditemukan. Silakan coba lagi.\n");
        return 0;
    }
    else{
        printf("Folder konfigurasi ditemukan!\n");
        return 1;
    }
}

void readUmumCFG(char * path, int *n_min_important, int *n_pagination){
    char umum_path[2000];
    snprintf(umum_path, sizeof(umum_path), "%s/%s", path, "umum.config");
    // printf("%s\n", umum_path);
    STARTWORDFILE(umum_path);
    *n_pagination = wordToIntFILE(currentWordFILE);
    ADVWORDFILE();
    *n_min_important = wordToIntFILE(currentWordFILE);
}

// int main(){
//     loadUI();
//     return 0;
// }