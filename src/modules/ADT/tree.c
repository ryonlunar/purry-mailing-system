#include "tree.h"

// Create an empty tree
Tree* createTree() {
    Tree* tree = (Tree*)malloc(sizeof(Tree));
    tree->root = NULL;
    return tree;
}

// Create a new tree node with a maximum of n children
TreeNode* createNode(int data, int n) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = data;
    newNode->child_count = 0;
    newNode->parent = NULL;
    newNode->children = (TreeNode**)malloc(n * sizeof(TreeNode*));
    for (int i = 0; i < n; i++) {
        newNode->children[i] = NULL;
    }
    return newNode;
}

// Add a child node to the parent node
void addChild(TreeNode* parent, TreeNode* child) {
    if (parent == NULL || child == NULL) {
        printf("Error: Parent or child node is NULL.\n");
        return;
    }
    parent->children[parent->child_count++] = child;
    child->parent = parent;
}

// Traverse the tree (Pre-order traversal)
void traverseTree(TreeNode* node) {
    if (node == NULL) return;

    // Print the current node's data
    printf("%d ", node->data);

    // Recursively traverse each child
    for (int i = 0; i < node->child_count; i++) {
        traverseTree(node->children[i]);
    }
}

// Free the memory allocated for the tree
void freeTree(TreeNode* node) {
    if (node == NULL) return;

    // Free all children recursively
    for (int i = 0; i < node->child_count; i++) {
        freeTree(node->children[i]);
    }

    // Free the current node
    free(node->children);
    free(node);
}
