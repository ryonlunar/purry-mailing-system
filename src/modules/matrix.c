#include <stdio.h>
#include "matrix.h"

/* ********** PRIMITIF ********** */
/* ********** Konstruktor Matriks ********** */
void createMatrix(int nRows, int nCols, Matrix *m){
    ROW_EFF(*m) = nRows;
    COL_EFF(*m) = nCols;
    
    int i, j;
    for (i = 0; i < nRows; i++){
        for (j = 0; j < nCols; j++){
            ELMT(*m, i, j) = 0;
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

boolean isIdxEff(Matrix m, IdxType i, IdxType j){
    return ((i >= 0 && i < ROW_EFF(m)) && (j >= 0 && j < COL_EFF(m)));
}

ElType getElmt(Matrix m, IdxType i, IdxType j){
    return m.mem[i][j];
}

void setRowEff(Matrix *m, int nRows){
    ROW_EFF(*m) = nRows;
}

void setColEff(Matrix *m, int nCols){
    COL_EFF(*m) = nCols;
}

void setElmt(Matrix *m, IdxType i, IdxType j, ElType x){
    (*m).mem[i][j] = x;
}

/* ********** Assignment Matriks ********** */
void copyMatrix(Matrix mIn, Matrix *mOut){
    ROW_EFF(*mOut) = ROW_EFF(mIn);
    COL_EFF(*mOut) = COL_EFF(mIn);

    int i, j;
    for (i = 0; i < ROW_EFF(mIn); i++){
        for (j = 0; j < COL_EFF(mIn); j++){
            ELMT(*mOut, i, j) = ELMT(mIn, i, j);
        }
    }
}

void readMatrix(Matrix *m, int nRow, int nCol){
    createMatrix(nRow, nCol, m);

    int i, j;
    for (i = 0; i < nRow; i++){
        for (j = 0; j < nCol; j++){
            scanf("%d", &ELMT(*m, i, j));
        }
    }
}

void displayMatrix(Matrix m){
    int i, j;
    for (i = 0; i < ROW_EFF(m); i++){
        for (j = 0; j < COL_EFF(m); j++){
            if (ELMT(m, i, j) < 10){
                printf(" 0%d", ELMT(m, i, j));
            }
            else {
                printf(" %d", ELMT(m, i, j)); 
            }
            printf(" |");
        }
        if (i < ROW_EFF(m) - 1){
            printf("\n");
        }
    }
}
