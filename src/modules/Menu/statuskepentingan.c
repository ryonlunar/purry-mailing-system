#include <stdio.h>
#include <stdlib.h>
#include "statuskepentingan.h"
// #include "matrix.c"

void initStatusKepentingan(StatusKepentingan *S){
    createMatrix(MAX_USER, MAX_USER, &MATRIX(*S));
    for (int i = 0; i < MAX_USER; i++){
        for (int j = 0; j < MAX_USER; j++){
            setElmtM((&MATRIX(*S)), i, j, 0);
        }
    }
}

int getStatusKepentingan(StatusKepentingan status_kepentingan, int id_pengirim, int id_penerima){
    return getElmtM(MATRIX(status_kepentingan), id_pengirim - 1, id_penerima - 1);
}

void tambahKepentingan(StatusKepentingan *S, int id_pengirim, int id_penerima){
    int current_status = getElmtM(MATRIX(*S), id_pengirim - 1, id_penerima - 1);
    setElmtM(&MATRIX(*S), id_pengirim - 1, id_penerima - 1, current_status + 1);
}

void updateStatusKepentingan(StatusKepentingan *status_kepentingan, ListDin email_data){
    initStatusKepentingan(status_kepentingan);
    int i;
    for (i = 0; i < listLengthDin(email_data); i++){
        DraftEmail email = ELMTDin(email_data, i);
        tambahKepentingan(status_kepentingan, getDraftEmailSenderID(email), getDraftEmailReceiverID(email));
        tambahKepentingan(status_kepentingan, getDraftEmailSenderID(email), getDraftEmailCCID(email));
    }
}

void displayStatusKepentingan(StatusKepentingan S, int n_user){
    int i, j;
    N_USER(S) = n_user;

    // Calculate the total width of the table
    int table_width = 6 + n_user * 5; // 6 for "| ID |" and each user column takes 5 chars (" xx |")

    // Print the title centered within the table width
    int title_length = 18; // Length of "status kepentingan"
    int left_padding = (table_width - title_length) / 2;
    int right_padding = table_width - title_length - left_padding;

    for (i = 0; i < left_padding; i++) printf(" ");
    printf("status kepentingan");
    for (i = 0; i < right_padding; i++) printf(" ");
    printf("\n");

    // batas
    printf("|----");
    for (i = 0; i < N_USER(S); i++){
        printf("-----");
    }
    printf("|\n");

    // Menampilkan kolom penerima
    printf("| ID |");
    for (j = 0; j < N_USER(S); j++){
        printf(" %02d |", j + 1);
    }
    printf("\n");

    // batas
    printf("|----");
    for (i = 0; i < N_USER(S); i++){
        printf("-----");
    }
    printf("|\n");


    // Menampilkan baris pengirim
    for (i = 0; i < N_USER(S); i++){
        printf("| %02d |", i + 1);
        for (j = 0; j < N_USER(S); j++){
            printf(" %02d |", ELMT_M(MATRIX(S), i, j));
        }
        printf("\n");
    }
    
    // batas
    printf("|----");
    for (i = 0; i < N_USER(S); i++){
        printf("-----");
    }
    printf("|\n");
    
}


// int main(){
//     StatusKepentingan S;
//     initStatusKepentingan(&S);
//     tambahKepentingan(&S, 1, 2);
//     tambahKepentingan(&S, 1, 3);
//     tambahKepentingan(&S, 2, 1);
//     tambahKepentingan(&S, 2, 5);
//     tambahKepentingan(&S, 3, 5);
//     displayStatusKepentingan(S, 5);
// }
