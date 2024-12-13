#ifndef buatdraft_h
#define buatdraft_h

#include "../ADT/draftemail.h"
#include "../ADT/prioqueue.h"
#include "../ADT/stack.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/mesinkata.h"
#include "../ADT/user.h"
#include "../ADT/listdindraft.h"
#include "enkripsi.h"

extern int n_draft_email;

void onOpenDraftEmail(User user, ListStatik daftar_user, int n_user, int *n_draft_email);

boolean checkValidDraftEmail(int id_penerima, int id_cc, char * subject, char * body);

void showBuatDraftHelp() ;

#endif