#include "save.h"

// how to run this files : gcc -I ../ADT/listdindraft.c ../ADT/listuserstatik.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c

void saveData(char* path){
    char email_config_path[255];
    char pengguna_config_path[255];
    char umum_config_path[255];
    char matrix_config_path[255];

    snprintf(email_config_path, sizeof(email_config_path), "%s/%s", path, "email.config");
    snprintf(pengguna_config_path, sizeof(pengguna_config_path), "%s/%s", path, "pengguna.config");
    snprintf(umum_config_path, sizeof(umum_config_path), "%s/%s", path, "umum.config");
    snprintf(matrix_config_path, sizeof(matrix_config_path), "%s/%s", path, "sibuk.config");

    FILE * email_config_file = fopen(email_config_path, "w");
    n_draft_email = listLengthDin(draft_email_data);
    fprintf(email_config_file, "%d\n", n_draft_email);

    for(int i = 0; i < n_draft_email; i++){
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].email_id);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].sender_id);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].receiver_id);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].cc_id);
        fprintf(email_config_file, "%04d-%02d-%02d %02d:%02d:%02d\n", draft_email_data.buffer[i].timestamp.year, draft_email_data.buffer[i].timestamp.month, draft_email_data.buffer[i].timestamp.day, draft_email_data.buffer[i].timestamp.hour, draft_email_data.buffer[i].timestamp.minute, draft_email_data.buffer[i].timestamp.second);
        fprintf(email_config_file, "%s\n", draft_email_data.buffer[i].subject.TabWord);

        char * body = draft_email_data.buffer[i].body.TabWord;
        for(int j = 0; j < draft_email_data.buffer[i].body.Length; j++){
            if(body[j] == '\n'){
                fprintf(email_config_file, "\\");
            } else {
                fprintf(email_config_file, "%c", body[j]);
            }
        }
        fprintf(email_config_file, "\n");
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].reply_to);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].status_penerima);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].status_cc);
        fprintf(email_config_file, "%d\n", draft_email_data.buffer[i].star);
    }

    fclose(email_config_file);

    FILE * pengguna_config_file = fopen(pengguna_config_path, "w");
    fprintf(pengguna_config_file, "%d\n", n_user);

    for(int i = 0; i < n_user; i++){
        fprintf(pengguna_config_file, "%s\n", user_data.contents[i].id.TabWord);
        fprintf(pengguna_config_file, "%s\n", user_data.contents[i].email.TabWord);
        fprintf(pengguna_config_file, "%s\n", user_data.contents[i].password.TabWord);
    }

    fclose(pengguna_config_file);

    FILE * umum_config_file = fopen(umum_config_path, "w");
    fprintf(umum_config_file, "%d\n", n_pagination);
    fprintf(umum_config_file, "%d\n", n_min_important);

    fclose(umum_config_file);

    FILE * matrix_config_file = fopen(matrix_config_path, "w");
    for(int i = 0; i < n_user; i++){
        fprintf(matrix_config_file, "%d\n", i+1);
        for(int j = 0; j < 24; j++){
            for(int k = 0; k < 7; k++){
                fprintf(matrix_config_file, "%d", matrix_kesibukan[i].mem[j][k]);
            }
            fprintf(matrix_config_file, "\n");
        }
    }
    fclose(matrix_config_file);

}

void saveUI(){
    Word input;
    char path[255];
    boolean isValid = false;

    while(!isValid){
    inputCommand("Masukkan nama folder konfigurasi: ", &input);

    if(checkConfigFolderSave(input,path)){
        isValid = true;
        printf("file path : %s\n", path);
        }
    }
    saveData(path);
}

int checkConfigFolderSave(Word word, char * path){
    char* base_path = "config/"; // Base path
    char full_path[2000]; // Full path
    struct stat path_stat;

    if(!checkFolderName(word)){
        printf("Nama folder tidak valid\n");
        return 0;
    } else {
        snprintf(full_path, sizeof(full_path), "%s%s", base_path, word.TabWord);
        customStrcpy(path, full_path);
    }
    // printf("Full path config    : %s\n", full_path);

    if(stat(full_path, &path_stat) == -1){
        printf("Belum terdapat folder bernama : %s. Akan dilakukan pembuatan folder bernama : %s terlebih dahulu\n\n", word.TabWord, word.TabWord);

        printf("Mohon tunggu...\n");
        printf("1...\n");
        printf("2...\n");
        printf("3...\n");

        if(mkdir(full_path, 0755) == -1){
            printf("Gagal membuat folder konfigurasi\n");
            return 0;
        } else {
            printf("Folder konfigurasi berhasil dibuat!\n");
            return 1;
        }
    } else {
        printf("Folder: %s telah ditemukan!\n", word.TabWord);
        return 1;
    }

    
}

int checkFolderName(Word word){
    int i = 0;
    while (i < word.Length)
    {
        // printf("char : %c", word.TabWord[i]);
        if (word.TabWord[i] == '<' || word.TabWord[i] == '>' || word.TabWord[i] == ':' || word.TabWord[i] == '"' || word.TabWord[i] == '/' || word.TabWord[i] == '\\' || word.TabWord[i] == '|' || word.TabWord[i] == '?' || word.TabWord[i] == '*' || word.TabWord[i] == ' ' || i >= 255)
        {
            return 0;
        }
        i++;
    }
    return i;
}