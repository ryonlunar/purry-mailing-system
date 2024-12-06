#ifndef REPLY_H
#define REPLY_H

#include "../ADT/boolean.h"
#include "../ADT/listuserstatik.h"
#include "../ADT/listdindraft.h"
#include "../ADT/tree.h"
#include "../ADT/draftemail.h"
#include "../ADT/user.h"
#include "../ADT/mesinkata.h"
#include "../ADT/mesinkarakter.h"
#include "../ADT/mesinkatafile.h"
#include "../ADT/mesinkarakterfile.h"
#include "load.h"

void replyTo(User current_user, ListDin *draft_email_data, ListStatik user_data);

void findReplyDraftEmail(ListDin draft_email_data, int id, Tree * reply_tree);

void printAllReply(ListDin draft_email_data, TreeNode * node);

#endif
