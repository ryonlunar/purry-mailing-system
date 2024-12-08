#include "reply.h"

extern int n_user;
extern int n_draft_email;

// how to run this file : gcc -I./ADT load.c reply.c ../ADT/draftemail.c ../ADT/listdindraft.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c ../ADT/tree.c -o reply.out


void replyTo(User current_user, ListDin *draft_email_data, ListStatik user_data){
    Tree *reply_tree = createTree();
    Word input;
    TreeNode *undef_tree = createNode(-1, 1000000);
    for(int i = 0; i < n_draft_email; i++){
        if(draft_email_data->buffer[i].reply_to == -1){
            addChild(undef_tree, createNode(i, 1000000));
        } 
        else {
            addChild(reply_tree->root->children[draft_email_data->buffer[i].reply_to], createNode(i, 1000000));
        }
    }

    // PROTOTYPE
    inputCommand("Masukkan email yg ingin di lihat: ", &input);
    int id = -1;
    for(int i = 0; i < n_draft_email; i++){
        if(draft_email_data->buffer[i].email_id == charToInt(input.TabWord)){
            id = i;
            break;
        }
    }
    findReplyDraftEmail(*draft_email_data, id, reply_tree);
}


void findReplyDraftEmail(ListDin draft_email_data, int id, Tree * reply_tree){
    if(reply_tree->root->data == id){
        printAllReply(draft_email_data, reply_tree->root);
        return;
    }
}

void printAllReply(ListDin draft_email_data, TreeNode * node){
    if(node->child_count == 0){
        printDraftEmail(draft_email_data.buffer[node->data]);
        return;
    }

    printDraftEmail(draft_email_data.buffer[node->data]);
    for(int i = 0; i < node->child_count; i++){
        printAllReply(draft_email_data, node->children[i]);
    }
}

// int main(){
//     User current_user;
//     loadUI();
//     current_user = getUserByID(user_data, n_user, 1);
//     printf("current user: %s\n", current_user.email.TabWord);
//     replyTo(current_user, &draft_email_data, user_data);
// }


