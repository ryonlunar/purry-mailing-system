#include "matrix.h"
#include <stdio.h>
#include "boolean.h"

Matrix matrix_kesibukan[22];
// extern int n_user;

// how to run this file: gcc -I./ADT matrix.c mesinkatafile.c mesinkarakterfile.c mesinkata.c mesinkarakter.c datetime.c

/* ********** PRIMITIF ********** */
/* ********** Konstruktor Matriks ********** */
void createMatrix(int nRows, int nCols, Matrix *m){
    ROW_EFF(*m) = nRows;
    COL_EFF(*m) = nCols;
    
    int i, j;
    for (i = 0; i < nRows; i++){
        for (j = 0; j < nCols; j++){
            ELMT_M(*m, i, j) = 0;
        }
    }
}

/* ********** Selektor Matriks ********** */
boolean isMatrixIdxValid(int i, int j){
    return ((i >= 0 && i < ROW_CAP) && (j >= 0 && j < COL_CAP));
}

IdxType getRowEff(Matrix m){
    return ROW_EFF(m);
}

IdxType getColEff(Matrix m){
    return COL_EFF(m);
}

boolean isIdxEffM(Matrix m, IdxType i, IdxType j){
    return ((i >= 0 && i < ROW_EFF(m)) && (j >= 0 && j < COL_EFF(m)));
}

ElTypeMatrix getElmtM(Matrix m, IdxType i, IdxType j){
    return m.mem[i][j];
}

void setRowEff(Matrix *m, int nRows){
    ROW_EFF(*m) = nRows;
}

void setColEff(Matrix *m, int nCols){
    COL_EFF(*m) = nCols;
}

void setElmtM(Matrix *m, IdxType i, IdxType j, ElTypeMatrix x){
    (*m).mem[i][j] = x;
}

/* ********** Assignment Matriks ********** */
void copyMatrix(Matrix mIn, Matrix *mOut){
    ROW_EFF(*mOut) = ROW_EFF(mIn);
    COL_EFF(*mOut) = COL_EFF(mIn);

    int i, j;
    for (i = 0; i < ROW_EFF(mIn); i++){
        for (j = 0; j < COL_EFF(mIn); j++){
            ELMT_M(*mOut, i, j) = ELMT_M(mIn, i, j);
        }
    }
}

void readMatrix(Matrix *m, int nRow, int nCol){
    createMatrix(nRow, nCol, m);

    int i, j;
    for (i = 0; i < nRow; i++){
        for (j = 0; j < nCol; j++){
            scanf("%d", &ELMT_M(*m, i, j));
        }
    }
}

void readMatrixCFG(int n_user, Matrix *matrix_kesibukan, char *path){
    char kesibukan_path[255];
    snprintf(kesibukan_path, sizeof(kesibukan_path), "%s/%s", path, "sibuk.config");
    printf("path : %s\n", kesibukan_path);

    for (int m = 0; m < n_user; m++) {
        createMatrix(25, 8, &matrix_kesibukan[m]); // Initialize the matrix
    }

    STARTWORDFILE(kesibukan_path);
    // int id = wordToIntFILE(currentWordFILE);
    for(int i = 0; i < n_user; i++){
        ADVWORDFILE();
            for(int k = 0; k < 24; k++){
                for(int j = 0; j < currentWordFILE.Length; j++){
                    matrix_kesibukan[i].mem[k][j]= currentWordFILE.TabWord[j] - '0';
                    // printf("%d ", matrix_kesibukan[i].mem[k][j]);
                }
            // printf("\n");
            ADVWORDFILE();
        }
        // printf("\n");
    }
}

// int main (){
//     int n_user = 3;
//     readMatrixCFG(n_user, matrix_kesibukan, "../../../config/admin");
//     for(int i = 0; i < n_user; i++){
//         for(int j = 0; j < 23; j++){
//             for(int k = 0; k < 7; k++){
//                 printf("%d ", matrix_kesibukan[i].mem[j][k]);
//             }
//             printf("\n");
//         }
//         printf("\n");
//     }
//     return 0;
// }