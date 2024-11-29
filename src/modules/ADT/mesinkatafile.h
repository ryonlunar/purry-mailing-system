/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATAFILE_H__
#define __MESINKATAFILE_H__

#include "boolean.h"
#include "mesinkarakterfile.h"
#include "mesinkata.h"
#include "mesinkarakter.h"
#include <stdio.h>
#include "datetime.h"

#define NMaxFILE 1001
#define BLANKFILE '\n'

// typedef struct
// {
//    char TabWord[NMaxFILE]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
//    int Length;
// } Word;

/* State Mesin Word */
extern boolean EndWordFILE;
extern Word currentWordFILE;

void IgnoreBlanksFILE();
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORDFILE(char * path);
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORDFILE();
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWordFILE();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

boolean strcompFILE(char *str1, char *str2);
/* Mengembalikan 1 jika str1 sama dengan str2, 0 jika tidak */

void cpyStringToWordFILE(char *value, Word *Output, boolean check_newline);
/* Copy ekspresi string ke data type Word */

void lowerCaseFILE(char *value);
/* Lower case ekspresi string */

void intToCharFILE(int n, char *buffer);

void printWordFILE(Word word);

int wordToIntFILE(Word word);

char wordToCharFILE(Word word);

boolean wordToBooleanFILE(Word word);

DateTime wordToDateTimeFILE(Word word);

void wordToStringFILE(Word word, char *buffer);

void copyWordwWordFILE(Word *Output , Word *Input);

void customStrcpy(char *dest, const char *src);

#endif