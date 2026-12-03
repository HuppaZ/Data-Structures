#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/linked_list.h"

void test_create_linked_list() {
    LinkedList* list = linked_list_create();
    assert(list != NULL);
    assert(list->head == NULL);
    assert(list->size == 0);
    linked_list_destroy(list);
    printf("✓ test_create_linked_list passed\n");
}

void test_push_front() {
    LinkedList* list = linked_list_create();
    linked_list.push_front(list, 10);
    assert(list->size == 1);
    assert(list->head->data == 10);
    
    linked_list.push_front(list, 20);
    assert(list->size == 2);
    assert(list->head->data == 20);
    linked_list.destroy(list);
    printf("✓ test_push_front passed\n");
}

void test_push_back() {
    LinkedList* list = linked_list.create();
    linked_list.push_back(list, 10);
    assert(list->size == 1);
    linked_list.push_back(list, 20);
    assert(list->size == 2);
    linked_list.destroy(list);
    printf("✓ test_push_back passed\n");
}

void test_search() {
    LinkedList* list = linked_list.create();
    linked_list.push_back(10);
    linked_list.push_back(20);
    linked_list.push_back(30);
    
    assert(linked_list.search(list, 20) == 1);
    linked_list.destroy(list);
    printf("✓ test_search passed\n");
}

void test_delete_head() {
    LinkedList* list = linked_list.create();
    linked_list.push_back(10);
    linked_list.push_back(20);
    linked_list.push_back(30);
    
    linked_list.delete_head(list);
    linked_list.assert_size(list, 2);
    linked_list.destroy(list);
    printf("✓ test_delete_head passed\n");
}

void test_delete_tail() {
    LinkedList* list = linked_list.create();
    linked_list.push_back(10);
    linked_list.push_back(20);
    linked_list.push_back(30);
    
    linked_list.delete_tail(list);
    linked_list.destroy(list);
    printf("✓ test_delete_tail passed\n");
}

void run_linked_list_tests() {
    printf("Running Linked List Tests...\n");
    test_create_linked_list();
    test_push_front();
    test_push_back();
    test_search();
    test_delete_head();
    test_delete_tail();
    printf("All Linked List tests passed!\n\n");
}

int main() {
    run_linked_list_tests();
    return 0;
}