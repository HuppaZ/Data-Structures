#include <stdio.h>
#include <stdlib.h>
#include "hash_table.h"

/* Simple hash function (djb2-style for integers) */
static unsigned int hash(int key, int capacity) {
    unsigned int h = 5381;
    h = ((h << 5) + h) + key;
    return h % capacity;
}

/* Create a new empty hash table */
HashTable* hash_table_create() {
    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    if (table == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    table->capacity = 16;
    table->size = 0;
    table->count = 0;

    table->entries = (HashEntry*)calloc(table->capacity, sizeof(HashEntry));
    if (table->entries == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(table);
        exit(EXIT_FAILURE);
    }

    return table;
}

/* Insert key-value pair into hash table */
void hash_table_insert(HashTable* table, int key, int value) {
    if (table == NULL) return;

    /* Resize if load factor exceeds 0.7 */
    if ((float)table->count / table->capacity > 0.7f) {
        int old_capacity = table->capacity;
        HashEntry* old_entries = table->entries;

        table->capacity *= 2;
        table->entries = (HashEntry*)calloc(table->capacity, sizeof(HashEntry));
        if (table->entries == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
        table->size = table->capacity;
        table->count = 0;

        /* Rehash old entries */
        for (int i = 0; i < old_capacity; i++) {
            if (old_entries[i].occupied && !old_entries[i].deleted) {
                hash_table_insert(table, old_entries[i].key, old_entries[i].value);
            }
        }

        free(old_entries);
    }

    unsigned int index = hash(key, table->capacity);

    /* Linear probing */
    while (table->entries[index].occupied && !table->entries[index].deleted) {
        if (table->entries[index].key == key) {
            /* Update existing key */
            table->entries[index].value = value;
            return;
        }
        index = (index + 1) % table->capacity;
    }

    table->entries[index].key = key;
    table->entries[index].value = value;
    table->entries[index].occupied = true;
    table->entries[index].deleted = false;
    table->count++;
    return;
}

/* Search for key and return value (or -1 if not found) */
int hash_table_search(HashTable* table, int key) {
    if (table == NULL) return -1;

    unsigned int index = hash(key, table->capacity);

    while (table->entries[index].occupied) {
        if (!table->entries[index].deleted && table->entries[index].key == key) {
            return table->entries[index].value;
        }
        index = (index + 1) % table->capacity;
    }

    return -1;
}

/* Delete key from hash table */
void hash_table_delete(HashTable* table, int key) {
    if (table == NULL) return;

    unsigned int index = hash(key, table->capacity);

    while (table->entries[index].occupied) {
        if (!table->entries[index].deleted && table->entries[index].key == key) {
            table->entries[index].deleted = true;
            table->count--;
            return;
        }
        index = (index + 1) % table->capacity;
    }
}

/* Print all entries in hash table */
void hash_table_print(const HashTable* table) {
    if (table == NULL) return;

    printf("Hash Table Contents:\n");
    for (int i = 0; i < table->capacity; i++) {
        if (table->entries[i].occupied && !table->entries[i].deleted) {
            printf("  Index %d: key=%d, value=%d\n", i, table->entries[i].key, table->entries[i].value);
        }
    }
    printf("Count: %d / Capacity: %d\n", table->count, table->capacity);
}

/* Destroy hash table and free memory */
void hash_table_destroy(HashTable* table) {
    if (table == NULL) return;
    free(table->entries);
    free(table);
}