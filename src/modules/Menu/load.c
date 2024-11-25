#include "../ADT/mesinkata.h"
#include "../ADT/mesinkarakter.h"
#include "load.h"

// how to run this file: gcc -I./ADT load.c ../ADT/draftemail.c ../ADT/listdindraft.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/datetime.c 
//../ADT/user.c ../ADT/liststatik.c 

void loadUI(){
    Word input;
    printf("Loading...\n");
    printf("Selamat Datang di PurryMail!\n\n");
    cpyStringToWord("", &input, false);
    printf("Masukkan folder konfigurasi untuk dimuat: ");
    STARTWORD();
    while (!EndWord)
    {
        cpyStringToWord(currentWord.TabWord, &input, false);
        ADVWORD();
    }

    if (checkConfigFolder(input)) {
        loadData();
    } else {
        loadUI();
    }
}

void loadData(){
    ListDin draft_email_data;
    // ListStatik user_data;
    int n_draft_email;
    int n_user;

    CreateListDin(&draft_email_data, 100);
    // CreateListStatik(&user_data);

    readDraftEmailCFG(&n_draft_email, &draft_email_data);
    for(int i = 0; i < n_draft_email; i++){
        printDraftEmail(draft_email_data.buffer[i]);printf("\n");
    }
    // readUserCFG(&user_data, &n_user);

}

int checkConfigFolder(const Word word){
    const char* base_path = "../../../config"; // Base path
    char full_path[255]; // Full path
    struct stat path_stat;
    snprintf(full_path, sizeof(full_path), "%s/%s", base_path, word.TabWord);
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