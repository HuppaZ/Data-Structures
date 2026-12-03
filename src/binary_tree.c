#include <stdio.h>
#include <stdlib.h>
#include "binary_tree.h"

static TreeNode* create_node(int key, int value) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

BinaryTree* binary_tree_create() {
    BinaryTree* tree = (BinaryTree*)malloc(sizeof(BinaryTree));
    if (tree == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    tree->root = NULL;
    tree->size = 0;
    return tree;
}

void binary_tree_insert(BinaryTree* tree, int key, int value) {
    if (tree == NULL) return;
    TreeNode* new_node = create_node(key, value);
    if (tree->root == NULL) {
        tree->root = new_node;
        tree->size = 1;
        return;
    }
    TreeNode* current = tree->root;
    while (1) {
        if (key < current->key) {
            if (current->left == NULL) {
                current->left = new_node;
                break;
            }
            current = current->left;
        } else if (key > current->key) {
            if (current->right == NULL) {
                current->right = new_node;
                break;
            }
            current = current->right;
        } else {
            current->value = new_node->value;
            free(new_node);
            return;
        }
    }
    tree->size++;
}

int binary_tree_search(BinaryTree* tree, int key) {
    if (tree == NULL) return -1;
    TreeNode* current = tree->root;
    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return current->value;
        }
    }
    return -1;
}

void binary_tree_delete(BinaryTree* tree, int key) {
    if (tree == NULL) return;
    TreeNode** current = &tree->root;
    while (*current != NULL) {
        if (key < (*current)->key) {
            current = &(*current)->left;
        } else if (key > (*current)->key) {
            current = &(*current)->right;
        } else {
            TreeNode* to_delete = *current;
            if (to_delete->left == NULL && to_delete->right == NULL) {
                *current = NULL;
                free(to_delete);
                tree->size--;
                return;
            }
            if (to_delete->left == NULL) {
                *current = to_delete->right;
                free(to_delete);
                tree->size--;
                return;
            }
            if (to_delete->right == NULL) {
                *current = to_delete->left;
                free(to_delete);
                tree->size--;
                return;
            }
            TreeNode** successor_parent = &(*current)->right;
            TreeNode* successor = (*current)->right;
            while (successor->left != NULL) {
                successor_parent = &successor->left;
                successor = successor->left;
            }
            (*current)->key = successor->key;
            (*current)->value = successor->value;
            *successor_parent = successor->right;
            free(successor);
            tree->size--;
            return;
        }
    }
}

void binary_tree_inorder_traversal(const BinaryTree* tree, void (*visit)(int key, int value)) {
    if (tree == NULL) return;
    inorder_traversal_helper(tree->root, visit);
}

void inorder_traversal_helper(const TreeNode* node, void (*visit)(int key, int value)) {
    if (node == NULL) return;
    if (node->left != NULL) {
        inorder_traversal_helper(node->left, visit);
    }
    visit(node->key, node->value);
    if (node->right != NULL) {
        inorder_traversal_helper(node->right, visit);
    }
}

void binary_tree_destroy(BinaryTree* tree) {
    if (tree == NULL) return;
    if (tree->root != NULL) {
        inorder_traversal_helper(tree->root, NULL);
    }
    free(tree);
}