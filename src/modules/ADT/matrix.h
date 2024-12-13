/* File: matrix.h */
/* Definisi Matriks */

#ifndef __MATRIX_H_
#define __MATRIX_H_

#include "boolean.h"
#include "mesinkatafile.h"
#include "mesinkata.h"
#include "mesinkarakter.h"
#include "mesinkarakterfile.h"
#include "datetime.h"

/* Ukuran maksimum baris dan kolom */
#define ROW_CAP 100
#define COL_CAP 100

typedef int IdxType; /* Indeks baris, kolom */
typedef int ElTypeMatrix;
typedef struct
{
    ElTypeMatrix mem[ROW_CAP][COL_CAP];
    int rowEff; /* banyaknya/ukuran baris yang terdefinisi */
    int colEff; /* banyaknya/ukuran baris yang terdefinisi */
} Matrix;

extern Matrix matrix_kesibukan[22];

/* rowEff >= 1 dan colEff >= 1 */
/* Indeks matriks yang digunakan: [0..ROW_CAP-1][0..COL_CAP-1] */
/* Memori matriks yang dipakai selalu di "ujung kiri atas" */


/* ********** PRIMITIF ********** */
/* ********** Konstruktor Matriks ********** */
void createMatrix(int nRows, int nCols, Matrix *m);
/* Membentuk sebuah Matrix m "kosong" yang siap diisi berukuran nRows x nCols di "ujung kiri" memori */
/* I.S. nRows dan nCols valid untuk memori matriks yang dibuat */
/* F.S. terbentuk Matriks m sesuai dengan definisi di atas */

/* ********** Selektor Matriks ********** */
#define ROW_EFF(M) (M).rowEff
#define COL_EFF(M) (M).colEff
#define ELMT_M(M, i, j) (M).mem[(i)][(j)]

boolean isMatrixIdxValid(int i, int j);
/* Mengirimkan true jika i, j, adalah indeks valid untuk matriks apapun */

IdxType getRowEff(Matrix m);
/* Mengirimkan indeks baris terakhir/terbesar dari Matrix m */

IdxType getColEff(Matrix m);
/* Mengirimkan indeks kolom terakhir/terbesar dari Matrix m */

boolean isIdxEffM(Matrix m, IdxType i, IdxType j);
/* Mengirimkan true jika i, j adalah indeks efektif bagi Matrix m */

ElTypeMatrix getElmtM(Matrix m, IdxType i, IdxType j);
/* Mengirimkan elemen m(i, j) */

void setRowEff(Matrix *m, int nRows);
/* I.S. Matrix m terdefinisi */
/* F.S. ROW_EFF(m) diisi dengan nRows */

void setColEff(Matrix *m, int nCols);
/* I.S. Matrix m terdefinisi */
/* F.S. COL_EFF(m) diisi dengan nCols */

void setElmtM(Matrix *m, IdxType i, IdxType j, ElTypeMatrix x);
/* I.S. Matrix m terdefinisi */
/* F.S. Elemen m(i, j) diisi dengan x */

/* ********** Assignment Matriks ********** */
void copyMatrix(Matrix mIn, Matrix *mOut);
/* MMelakukan assignment mOut <- mIn */

void readMatrix(Matrix *m, int nRows, int nCols);
/* I.S. isIdxValid (nRows, nCols) */
/* F.S. Matrix m terdefinisi nilai elemen efektifnya, berukuran nRows x nCols */
/* Proses: Melakukan CreateMatrix(m, nRows, nCols) dan mengisi nilai efetifnya */
/* Membaca nilai elemen per baris dan kolom */

void readMatrixCFG(int n_user, Matrix *matrix_kesibukan, char *path);

#endif