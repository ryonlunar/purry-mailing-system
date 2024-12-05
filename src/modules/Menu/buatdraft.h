#ifndef buatdraft_h
#define buatdraft_h

#include "../ADT/draftemail.h"
#include "../ADT/prioqueue.h"
#include "../ADT/stack.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/mesinkata.h"
#include "../ADT/user.h"
#include "../ADT/listdindraft.h"

void onOpenDraftEmail(User user, ListStatik daftar_user, int n_user, PrioQueue *daftar_inbox);

#endif