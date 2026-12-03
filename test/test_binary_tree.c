#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/binary_tree.h"

void test_create_binary_tree() {
    BinaryTree* tree = binary_tree_create();
    assert(tree != NULL);
    assert(tree->root == NULL);
    assert(tree->size == 0);
    binary_tree_destroy(tree);
    printf("✓ test_create_binary_tree passed\n");
}

void test_insert_and_search() {
    BinaryTree* tree = binary_tree_create();
    binary_tree_insert(tree, 50, 500);
    binary_tree_insert(tree, 30, 300);
    binary_tree_insert(tree, 70, 700);
    binary_tree_insert(tree, 20, 200);
    binary_tree_insert(tree, 40, 400);
    
    assert(binary_tree_search(tree, 50) == 500);
    assert(binary_tree_search(tree, 30) == 300);
    binary_tree_destroy(tree);
    printf("✓ test_insert_and_search passed\n");
}

void test_update_key() {
    BinaryTree* tree = binary_tree_create();
    binary_tree_insert(tree, 50, 500);
    binary_tree_insert(tree, 50, 999);  // Update
    
    assert(binary_tree_search(tree, 50) == 999);
    
    binary_tree_destroy(tree);
    printf("✓ test_update_key passed\n");
}

void test_delete() {
    BinaryTree* tree = binary_tree_create();
    binary_tree_insert(tree, 50, 500);
    binary_tree_insert(tree, 30, 300);
    binary_tree_insert(tree, 70, 700);
    
    assert(binary_tree_search(tree, 50) == 500);
    binary_tree_delete(tree, 50);
    assert(binary_tree_search(tree, 50) == -1);  // Deleted
    assert(binary_tree_search(tree, 30) == 300);  // Still exists
    binary_tree_destroy(tree);
    printf("✓ test_delete passed\n");
}

void test_tree_structure() {
    BinaryTree* tree = binary_tree_create();
    binary_tree_insert(tree, 50, 500);
    binary_tree_insert(tree, 30, 300);
    binary_tree_insert(tree, 70, 700);
    binary_tree_insert(tree, 20, 200);
    binary_tree_insert(tree, 40, 400);
    
    assert(binary_tree.size == 5);
    binary_tree_destroy(tree);
    printf("✓ test_tree_structure passed\n");
}

void run_binary_tree_tests() {
    printf("Running Binary Tree Tests...\n");
    test_create_binary_tree();
    test_insert_and_search();
    test_update_key();
    test_delete();
    test_tree_structure();
    printf("All Binary Tree tests passed!\n\n");
}

int main() {
    run_binary_tree_tests();
    return 0;
}