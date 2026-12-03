#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/queue.h"

void test_create_queue() {
    Queue* queue = queue_create();
    assert(queue != NULL);
    assert(queue_is_empty(queue));
    assert(queue->size == 0);
    queue_destroy(queue);
    printf("✓ test_create_queue passed\n");
}

void test_enqueue_dequeue() {
    Queue* queue = queue_create();
    queue_enqueue(queue, 10);
    queue_enqueue(queue, 20);
    
    assert(queue_front(queue) == 10);
    assert(queue->size == 2);
    
    assert(queue_dequeue(queue) == 10);
    assert(queue->size == 1);
    assert(queue_dequeue(queue) == 20);
    assert(queue_is_empty(queue));
    
    queue_destroy(queue);
    printf("✓ test_enqueue_dequeue passed\n");
}

void test_circular_buffer() {
    Queue* queue = queue_create();
    
    for (int i = 0; i < 10; i++) {
        queue_enqueue(queue, i);
    }
    
    for (int i = 0; i < 5; i++) {
        assert(queue_dequeue(queue) == i);
    }
    
    for (int i = 10; i < 15; i++) {
        queue_enqueue(queue, i);
    }
    
    assert(queue_dequeue(queue) == 5);
    assert(queue_dequeue(queue) == 6);
    assert(queue_dequeue(queue) == 8);
    assert(queue_dequeue(queue) == 10);
    assert(queue_is_empty(queue));
    
    queue_destroy(queue);
    printf("✓ test_circular_buffer passed\n");
}

void test_dynamic_resizing() {
    Queue* queue = queue_create();
    for (int i = 0; i < 100; i++) {
        queue_enqueue(queue, i);
    }
    assert(queue->size == 100);
    
    for (int i = 0; i < 100; i++) {
        assert(queue_dequeue(queue) == i);
    }
    
    queue_destroy(queue);
    printf("✓ test_dynamic_resizing passed\n");
}

void run_queue_tests() {
    printf("Running Queue Tests...\n");
    test_create_queue();
    test_enqueue_dequeue();
    test_circular_buffer();
    test_dynamic_resizing();
    printf("All Queue tests passed!\n\n");
}

int main() {
    run_queue_tests();
    return 0;
}