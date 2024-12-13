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

void printHierarchy(ListDin draft_email_data, TreeNode *node);

void replyTo(User current_user, ListDin *draft_email_data, ListStatik user_data, Tree *reply_tree, int email_id);

TreeNode* findNode(TreeNode* root, int target_data) ;

void debugPrintTree(TreeNode *node, int depth) ;

int getReplyDepth(Tree *reply_tree, int email_id, ListDin *draft_email_data, char*subject_ancestor) ;

#endif
