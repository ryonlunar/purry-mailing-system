#include "load.h"
#include "string.h"
int n_draft_email;
int n_user;

// how to run this file: gcc -I./ADT load.c ../ADT/draftemail.c ../ADT/listdindraft.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c 

void loadUI(){
    Word input;
    char path[255];
    boolean valid = false;
    printf("Loading...\n");
    printf("Selamat Datang di PurryMail!\n\n");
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
            loadData(path);
        } 
        else {
            ADV();
        }
        // printf("file path : %s\n", path);
    }
}

void loadData(char * path){

    CreateListDin(&draft_email_data, 100);
    readDraftEmailCFG(&n_draft_email, &draft_email_data, path);
    readUserCFG(&user_data, &n_user, path);
    // printf("Data Seluruh User:\n");
    // printList(user_data);
    // printf("\n");
    // printf("Data Seluruh Draft Email:\n");
    // for(int i = 0; i < n_draft_email; i++){
    //     printDraftEmail(draft_email_data.buffer[i]);printf("\n");
    // }

}

int checkConfigFolder(Word word, char *path){
    char* base_path = "../../../config/"; // Base path
    char full_path[255]; // Full path
    struct stat path_stat;
    if(strcomp(word.TabWord, " ", 1)){
        customStrcpy(full_path, base_path);
        printf("Folder konfigurasi tidak ditemukan. Silahkan type admin\n");
        return 0;
    }
    else{
        snprintf(full_path, sizeof(full_path), "%s%s", base_path, word.TabWord);
        // printf("Full path: %s\n", full_path);
        customStrcpy(path, full_path);
        // strcpy(path, full_path);
    }
    printf("Full path: %s\n", full_path);
    if (stat(full_path, &path_stat) == -1){
        printf("Folder konfigurasi tidak ditemukan. Silakan coba lagi.\n");
        return 0;
    }
    else{
        printf("Folder konfigurasi ditemukan!\n");
        return 1;
    }
}

int main(){
    loadUI();
    return 0;
}