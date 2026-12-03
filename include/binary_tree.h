#ifndef BINARY_TREE_H
#define BINARY_TREE_H

/* Binary Search Tree node structure */
typedef struct TreeNode {
    int key;
    int value;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

/* Binary Search Tree structure */
typedef struct {
    TreeNode* root;
    int size;
} BinaryTree;

/* Function prototypes */
BinaryTree* binary_tree_create();
void binary_tree_insert(BinaryTree* tree, int key, int value);
int binary_tree_search(BinaryTree* tree, int key);
void binary_tree_delete(BinaryTree* tree, int key);
void binary_tree_inorder_traversal(const BinaryTree* tree, void (*visit)(int key, int value));
void binary_tree_destroy(BinaryTree* tree);

/* Helper function for traversal */
void inorder_traversal_helper(const TreeNode* node, void (*visit)(int key, int value));

#endif // BINARY_TREE_H