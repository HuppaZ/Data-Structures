#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>

/* Node structure */
typedef struct Node {
    int data;
    struct Node* next;
} Node;

/* Linked list structure */
typedef struct {
    Node* head;
    int size;
} LinkedList;

/* Function prototypes */
LinkedList* linked_list_create();
void linked_list_push_front(LinkedList* list, int data);
void linked_list_push_back(LinkedList* list, int data);
void linked_list_delete_head(LinkedList* list);
void linked_list_delete_tail(LinkedList* list);
int linked_list_search(LinkedList* list, int value);
void linked_list_print(const LinkedList* list);
void linked_list_destroy(LinkedList* list);

#endif // LINKED_LIST_H