#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/hash_table.h"

void test_create_hash_table() {
    HashTable* table = hash_table_create();
    assert(table != NULL);
    assert(table->count == 0);
    assert(table->capacity == 16);
    hash_table_destroy(table);
    printf("✓ test_create_hash_table passed\n");
}

void test_insert_and_search() {
    HashTable* table = hash_table_create();
    hash_table_insert(table, 1, 100);
    hash_table_insert(table, 2, 200);
    hash_table_insert(table, 3, 300);
    
    assert(hash_table_search(table, 1) == 100);
    assert(hash_table_search(table, 2) == 200);
    assert(hash_table_search(table, 3) == 300);
    assert(hash_table_search(table, 4) == -1);  // Not found
    
    hash_table_destroy(table);
    printf("✓ test_insert_and_search passed\n");
}

void test_update_key() {
    HashTable* table = hash_table_create();
    hash_table_insert(table, 1, 100);
    hash_table_insert(table, 1, 999);  // Update
    
    assert(hash_table_search(table, 1) == 999);
    
    hash_table_destroy(table);
    printf("✓ test_update_key passed\n");
}

void test_delete() {
    HashTable* table = hash_table_create();
    hash_table_insert(table, 1, 100);
    hash_table_insert(table, 2, 200);
    
    assert(hash_table_search(table, 1) == 100);
    hash_table_delete(table, 1);
    assert(hash_table_search(table, 1) == -1);  // Deleted
    assert(hash_table_search(table, 2) == 200);  // Still exists
    
    hash_table_destroy(table);
    printf("✓ test_delete passed\n");
}

void test_many_insertions() {
    HashTable* table = hash_table_create();
    for (int i = 0; i < 1000; i++) {
        hash_table_insert(table, i, i * 10);
    }
    
    assert(hash_table_search(table, 500) == 5000);
    assert(hash_table_search(table, 999) == 9990);
    
    hash_table_destroy(table);
    printf("✓ test_many_insertions passed\n");
}

void run_hash_table_tests() {
    printf("Running Hash Table Tests...\n");
    test_create_hash_table();
    test_insert_and_search();
    test_update_key();
    test_delete();
    test_many_insertions();
    printf("All Hash Table tests passed!\n\n");
}

int main() {
    run_hash_table_tests();
    return 0;
}