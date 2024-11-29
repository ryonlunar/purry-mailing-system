#ifndef buatdraft_h
#define buatdraft_h

#include "draftemail.h"
#include "prioqueue.h"
#include "stack.h"

void onOpenDraftEmail(User user, ListStatik daftar_user, int n_user, PrioQueue *daftar_inbox);

#endif