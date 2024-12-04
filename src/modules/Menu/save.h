#ifndef __SAVE_H_
#define __SAVE_H_

#include "../ADT/draftemail.h"
#include "../ADT/user.h"
#include "../ADT/listdindraft.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/mesinkarakter.h"
#include "../ADT/mesinkata.h"
#include "../ADT/mesinkatafile.h"
#include "../ADT/mesinkarakterfile.h"
#include "../ADT/boolean.h"
#include "load.h"
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>

void saveData(char * path);

void saveUI();

int checkConfigFolderSave(Word word, char * path);

int checkFolderName(Word word);


#endif