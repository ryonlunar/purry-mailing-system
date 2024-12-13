/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "boolean.h"
#include "mesinkarakter.h"
#include <stdio.h>
#include "datetime.h"
#include "../Menu/style.h"

#define NMax 999
#define BLANK ' '

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void STARTWORD();
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD();
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

boolean strcomp(char *str1, char *str2, int comparedLength);
/* Mengembalikan 1 jika str1 sama dengan str2, 0 jika tidak */

void cpyStringToWord (char *value, Word *Output, boolean check_newline);
/* Copy ekspresi string ke data type Word */

void lowerCase (char *value);
/* Lower case ekspresi string */

void intToChar(int n, char *buffer);

void printWord(Word word);

int wordToInt(Word word);

char wordToChar(Word word);

boolean wordToBoolean(Word word);

DateTime wordToTimestamp(Word word);

void wordToString(Word word, char *buffer);

int charToInt(char *buffer);

void inputCommand(char * message ,Word *word);

void inputLongCommand(char * message, Word *input);

void truncate_string(const char *input, char *output, int max_length);

void parseCommand(Word *input, char *command, char *parameter, int *email_id) ;

boolean isStringEmpty(char *str);

Word concatWords(Word word1, Word word2);

void parseCommandEmail(Word *input, char *command, char *email);

int getStringLength(const char *str);

void printBorderLine(const char * cornerLeft, const char * cornerRight, const char * lineChar, int width) ;

void printBorderLineColor(const char *cornerLeft, const char *cornerRight, const char *lineChar, int width, const char *format);

void inputLongCommandCountWord(char * message, Word *input, int *wordcount);


#endif