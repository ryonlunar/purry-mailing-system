#include "../ADT/draftemail.h"
#include "../ADT/listdindraft.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/user.h"
#include "../ADT/mesinkata.h"
#include "../ADT/mesinkarakter.h"
#include <sys/stat.h>

extern int n_draft_email;
extern int n_user;

void loadData(char * path);

void loadUI();

int checkConfigFolder(const Word word, char * path);