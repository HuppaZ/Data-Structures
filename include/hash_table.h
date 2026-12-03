#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>

/* Entry in hash table */
typedef struct {
    int key;
    int value;
    bool occupied;
    bool deleted;
} HashEntry;

/* Hash table structure */
typedef struct {
    HashEntry* entries;
    int size;
    int capacity;
    int count;
} HashTable;

/* Function prototypes */
HashTable* hash_table_create();
void hash_table_insert(HashTable* table, int key, int value);
int hash_table_search(HashTable* table, int key);
void hash_table_delete(HashTable* table, int key);
void hash_table_print(const HashTable* table);
void hash_table_destroy(HashTable* table);

#endif // HASH_TABLE_H