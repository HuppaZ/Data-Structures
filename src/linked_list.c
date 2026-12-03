#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

static Node* create_node(int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

LinkedList* linked_list_create() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    if (list == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    list->head = NULL;
    list->size = 0;
    return list;
}

void linked_list_push_front(LinkedList* list, int data) {
    if (list == NULL) return;
    Node* new_node = create_node(data);
    new_node->next = list->head;
    list->head = new_node;
    list->size++;
}

void linked_list_push_back(LinkedList* list, int data) {
    if (list == NULL) return;
    Node* new_node = create_node(data);
    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
    list->size++;
}

void linked_list_delete_head(LinkedList* list) {
    if (list == NULL || list->head == NULL) return;
    Node* temp = list->head;
    list->head = list->head->next;
    free(temp);
    list->size--;
    if (list->size == 0) {
        list->head = NULL;
    }
}

void linked_list_delete_tail(LinkedList* list) {
    if (list == NULL || list->head == NULL) return;
    if (list->size == 1) {
        free(list->head);
        list->head = NULL;
        list->size = 0;
        return;
    }
    Node* current = list->head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    free(current->next);
    current->next = NULL;
    list->size--;
}

int linked_list_search(LinkedList* list, int value) {
    if (list == NULL) return 0;
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == value) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void linked_list_print(const LinkedList* list) {
    if (list == NULL) return;
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void linked_list_destroy(LinkedList* list) {
    if (list == NULL) return;
    Node* current = list->head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}