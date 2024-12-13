#include "reply.h"

extern int n_user;
extern int n_draft_email;

// how to run this file : gcc -I./ADT load.c reply.c ../ADT/draftemail.c ../ADT/listdindraft.c ../ADT/mesinkata.c ../ADT/mesinkarakter.c ../ADT/mesinkatafile.c ../ADT/mesinkarakterfile.c ../ADT/datetime.c ../ADT/user.c ../ADT/listuserstatik.c ../ADT/tree.c -o reply.out


#include "reply.h"

extern int n_user;
extern int n_draft_email;

// Fungsi untuk mencetak hierarki parent hingga root
void printHierarchy(ListDin draft_email_data, TreeNode *node) {
    if (node->data == -1) {
        return;
    }

    printHierarchy(draft_email_data, node->parent);
    // Cetak parent terlebih dahulu jika ada
    printf("\n[ %s ]\n", draft_email_data.buffer[node->data-1].subject.TabWord);
    printf("[---------------------------------------------------------------------------------------]\n");
    printf("| Email ID: EMAIL%03d\n", node->data);
    printf("| Subject: %s\n", draft_email_data.buffer[node->data-1].subject.TabWord);
    printf("| Pengirim: %s\n", getUserByID(user_data, n_user, draft_email_data.buffer[node->data-1].sender_id).email.TabWord);
    printf("| Penerima: %s\n", getUserByID(user_data, n_user, draft_email_data.buffer[node->data-1].receiver_id).email.TabWord);
    printf("| CC: %s\n", getUserByID(user_data, n_user, draft_email_data.buffer[node->data-1].cc_id).email.TabWord);
    printf("| Timestamp: %s\n", dateTimeToString(draft_email_data.buffer[node->data-1].timestamp));
    printf("[---------------------------------------------------------------------------------------]\n");
    printf(" %s\n", draft_email_data.buffer[node->data-1].body.TabWord);
    printf("[---------------------------------------------------------------------------------------]\n");
}

// Fungsi untuk membalas email
void replyTo(User current_user, ListDin *draft_email_data, ListStatik user_data, Tree *reply_tree, int email_id) {
    // Word input;

    reply_tree = createTree();
    reply_tree->root = createNode(-1, 100); // Misalnya root memiliki ID -1
    for (int i = 0; i < n_draft_email; i++) {
        int reply_to = draft_email_data->buffer[i].reply_to;
        TreeNode *new_node = createNode(draft_email_data->buffer[i].email_id, 100);
        
        if (reply_to == -1) {
            addChild(reply_tree->root, new_node);
        } else {
            TreeNode *parent = findNode(reply_tree->root, reply_to);
            if (parent != NULL) {
                addChild(parent, new_node);
            }
        }
    }

    // // Debug print untuk melihat struktur tree
    // printf("\n--- Debug Tree Structure ---\n");
    // debugPrintTree(reply_tree->root, 0);
    // printf("----------------------------\n");

    // inputCommand("Masukkan email ID yang ingin dilihat: ", &input);

    // // Konversi input ke integer ID
    // int email_id = charToInt(input.TabWord);

    // Cari node dengan ID sesuai
    TreeNode *target_node = findNode(reply_tree->root, email_id);
    // *depth = getReplyDepth(target_node);
    if (target_node != NULL) {
        // printf("Hierarki email:\n");
        printHierarchy(*draft_email_data, target_node->parent); // Cetak semua parent dan node
    } else {    
        printf("Email ID tidak ditemukan di hierarki draft.\n");
    }

    freeTree(reply_tree->root);
}

// Fungsi untuk mencari node berdasarkan data
TreeNode* findNode(TreeNode* root, int target_data) {
    if (root == NULL) return NULL; // Jika tree kosong atau node tidak ditemukan
    if (root->data == target_data) return root; // Jika data ditemukan pada node ini

    // Rekursif pada semua anak node
    for (int i = 0; i < root->child_count; i++) {
        TreeNode* result = findNode(root->children[i], target_data);
        if (result != NULL) return result; // Jika ditemukan, kembalikan node
    }
    return NULL; // Tidak ditemukan pada semua anak
}

// Fungsi untuk mencetak tree secara rekursif untuk debugging
void debugPrintTree(TreeNode *node, int depth) {
    if (node == NULL) return;

    // Indentasi berdasarkan level depth
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    // Cetak data dari node saat ini
    printf("Node ID: %d, Children Count: %d\n", node->data, node->child_count);

    // Rekursif untuk setiap anak node
    for (int i = 0; i < node->child_count; i++) {
        debugPrintTree(node->children[i], depth + 1);
    }
}

int getReplyDepth(Tree *reply_tree, int email_id, ListDin *draft_email_data, char * subject_ancestor) {
    reply_tree = createTree();
    reply_tree->root = createNode(-1, 100); // Misalnya root memiliki ID -1
    for (int i = 0; i < n_draft_email; i++) {
        int reply_to = draft_email_data->buffer[i].reply_to;
        TreeNode *new_node = createNode(draft_email_data->buffer[i].email_id, 100);
        
        if (reply_to == -1) {
            addChild(reply_tree->root, new_node);
        } else {
            TreeNode *parent = findNode(reply_tree->root, reply_to);
            if (parent != NULL) {
                addChild(parent, new_node);
            }
        }
    }

    // Cari node dengan ID sesuai
    TreeNode *target_node = findNode(reply_tree->root, email_id);
    int depth = 1;
    while (target_node->parent->data != -1) {
        depth++;
        target_node = target_node->parent;
    }
    customStrcpy(subject_ancestor, draft_email_data->buffer[target_node->data -1].subject.TabWord);
    freeTree(reply_tree->root);
        return depth;
}

// Fungsi utama
// int main() {
//     User current_user;
//     Tree reply_tree;
//     reply_tree = *createTree();
//     ListDin draft_email_data;
//     ListStatik user_data;

//     CreateListDin(&draft_email_data, 100);
//     CreateListStatik(&user_data);

//     readDraftEmailCFG(&n_draft_email, &draft_email_data, "../../../config/testing");
//     readUserCFG(&user_data, &n_user, "../../../config/testing");

//     current_user = getUserByID(user_data, n_user, 1);
//     printf("current user: %s\n", current_user.email.TabWord);

//     replyTo(current_user, &draft_email_data, user_data, &reply_tree,3);
//     // freeTree(&reply_tree);
// }



