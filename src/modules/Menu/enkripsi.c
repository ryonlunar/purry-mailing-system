#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "enkripsi.h"
#include "load.h"

unsigned long lcg(unsigned long seed) {
    unsigned long a = 1664525;
    unsigned long c = 1013904223;
    unsigned long m = 4294967296;
    
    seed = (a * seed + c) % m;
    return seed;
}

char generate_enkripsi_kapital(char c, unsigned long seed, boolean **huruf){
    unsigned long key = lcg(seed) % 26;

    c += key;
    if(c > 90) c-=26;

    while(*huruf[c-65]){
        c+=1;
        if(c > 90) c-=26;
    }

    *huruf[c-65] = true;
    return c;
}

char generate_enkripsi_nonkapital(char c, unsigned long seed, boolean **huruf){
    unsigned long key = lcg(seed) % 26;

    c += key;
    if(c > 122) c-=26;

    while(*huruf[c-97]){
        c+=1;
        if(c > 122) c-=26;
    }

    *huruf[c-97] = true;
    return c;
}

void enkripsi(Word *body){

    char key[53];
    boolean *hurufTerpilih = malloc(26 * sizeof(boolean)); // A = 0

    printf("\nEmail berhasil ter-enkripsi dengan kunci sebagai berikut:\n\n");

    // KAPITAL
    unsigned long p = (unsigned long)time(NULL) % 1000;
    int i = 0;
    while(i<26){
        hurufTerpilih[i] = false;
        i+=1;
    }
    i = 0;
    while (i<26){
        key[i] = generate_enkripsi_kapital('A'+i, p, &hurufTerpilih);
        printf("%c -> %c\n", 'A'+i, key[i]);
        i+=1;
        p+=1;
    }
    
    //KECIL
    p = (unsigned long)time(NULL) % 1000;
    i = 0;
    while(i<26){
        hurufTerpilih[i] = false;
        i+=1;
    }
    i = 0;
    while (i<26){
        key[i+26] = generate_enkripsi_nonkapital('a'+i, p, &hurufTerpilih);
        printf("%c -> %c\n", 'a'+i, key[i+26]);
        i+=1;
        p+=1;
    }
    key[52] = '\0';

    Word nama_file;
    inputCommand("Masukkan nama file tempat penyimpanan kunci >> ", &nama_file);
    char* base_path = "../../../config/";
    char full_path[2000];
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, specific_config_path);
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, nama_file.TabWord);

    char *temp = malloc(53 * sizeof(char));
    i = 0;
    while(i<53){
        temp[i] = key[i];
        i+=1;
    }

    FILE *sebuah_file = fopen(full_path, "w");
    fputs(temp, sebuah_file);
    fclose(sebuah_file);

    i = 0;
    while(i<(*body).Length){
        if((*body).TabWord[i] >= 65 && (*body).TabWord[i] <= 90){
            (*body).TabWord[i] = key[(*body).TabWord[i]-65];
        }else if((*body).TabWord[i] >= 97 && (*body).TabWord[i] <= 122){
            (*body).TabWord[i] = key[(*body).TabWord[i]-97+26];
        }
        i+=1;
    }

    printf("Kunci berhasil disimpan.\n\n");

}

void dekripsi(Word *body){

    char key[53];

    Word nama_file;
    inputCommand("Masukkan nama file tempat penyimpanan kunci >> ", &nama_file);
    char* base_path = "../../../config/";
    char full_path[2000];
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, specific_config_path);
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, nama_file.TabWord);

    FILE *sebuah_file = fopen(full_path, "r");

    fread(key, 1, 52, sebuah_file);
    key[52] = '\0';
    fclose(sebuah_file);

    int idx, i = 0;
    while(i<(*body).Length){
        if((*body).TabWord[i] >= 65 && (*body).TabWord[i] <= 90){
            idx = 0;
            while(key[idx] != (*body).TabWord[i]){
                idx+=1;
            }
            (*body).TabWord[i] = idx+65;
        }else if((*body).TabWord[i] >= 97 && (*body).TabWord[i] <= 122){
            idx = 26;
            while(key[idx] != (*body).TabWord[i]){
                idx+=1;
            }
            (*body).TabWord[i] = idx+97-26;
        }
        i+=1;
    }

    printf("\nEmail berhasil ter-dekripsi!\n\n");

}