#include "tree.h"

int main() {
    // Create the tree
    Tree* tree = createTree();
    
    // Create nodes
    tree->root = createNode(1, 3);  // Root node with a maximum of 3 children
    TreeNode* child1 = createNode(2, 2);
    TreeNode* child2 = createNode(3, 2);
    TreeNode* child3 = createNode(4, 2);
    
    // Build the tree structure
    addChild(tree->root, child1);
    addChild(tree->root, child2);
    addChild(tree->root, child3);
    addChild(child1, createNode(5, 0));
    addChild(child1, createNode(6, 0));
    addChild(child3, createNode(7, 0));
    addChild(child3, createNode(8, 0));
    addChild(child2, createNode(9, 0));
    addChild(child2, createNode(10, 0));

    // Traverse and print the tree
    printf("Tree traversal: ");
    traverseTree(tree->root);
    printf("\n");

    // Free the tree memory
    freeTree(tree->root);
    free(tree);

    return 0;
}
