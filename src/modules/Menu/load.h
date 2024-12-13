#include "../ADT/draftemail.h"
#include "../ADT/listdindraft.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/user.h"
#include "../ADT/mesinkata.h"
#include "../ADT/mesinkarakter.h"
#include "../ADT/matrix.h"
#include <sys/stat.h>

#ifndef __LOAD_H_
#define __LOAD_H_

extern int n_draft_email;
extern int n_user;
extern int n_pagination;
extern int n_min_important;
extern char specific_config_path[2000];
extern Matrix matrix_kesibukan[22];

void loadData(char * path);

void loadUI();

int checkConfigFolder(const Word word, char * path);

void readUmumCFG(char * path, int * n_pagination, int * n_min_important);

#endif