#ifndef _TREE_H_
#define _TREE_H_

#include <stdio.h>
#include <stdlib.h>

// Define a node in the n-ary tree
typedef struct TreeNode {
    int data;                          // Data stored in the node
    int child_count;                   // Number of children
    struct TreeNode** children;        // Array of pointers to child nodes
    struct  TreeNode* parent;
} TreeNode;

// Define the tree structure
typedef struct Tree {
    TreeNode* root;                    // Pointer to the root node
} Tree;

Tree* createTree();                                  // Create an empty tree
TreeNode* createNode(int data, int n);              // Create a new tree node
void addChild(TreeNode* parent, TreeNode* child);   // Add a child to a node
void traverseTree(TreeNode* node);                  // Traverse the tree
void freeTree(TreeNode* node);                      // Free allocated memory

#endif