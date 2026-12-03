#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../include/stack.h"

void test_create_stack() {
    Stack* stack = stack_create();
    assert(stack != NULL);
    assert(stack->top == -1);
    assert(stack->size == 0);
    stack_destroy(stack);
    printf("✓ test_create_stack passed\n");
}

void test_push_and_peek() {
    Stack* stack = stack_create();
    stack_push(stack, 10);
    assert(stack_peek(stack) == 10);
    assert(stack->size == 1);
    
    stack_push(stack, 20);
    assert(stack_peek(stack) == 20);
    assert(stack->size == 2);
    
    stack_destroy(stack);
    printf("✓ test_push_and_peek passed\n");
}

void test_pop() {
    Stack* stack = stack_create();
    stack_push(stack, 10);
    stack_push(stack, 20);
    
    assert(stack_pop(stack) == 20);
    assert(stack->size == 1);
    assert(stack_pop(stack) == 10);
    assert(stack->size == 0);
    
    stack_destroy(stack);
    printf("✓ test_pop passed\n");
}

void test_is_empty() {
    Stack* stack = stack_create();
    assert(stack_is_empty(stack));
    
    stack_push(stack, 1);
    assert(!stack_is_empty(stack));
    
    stack_pop(stack);
    assert(stack_is_empty(stack));
    
    stack_destroy(stack);
    printf("✓ test_is_empty passed\n");
}

void test_dynamic_resizing() {
    Stack* stack = stack_create();
    for (int i = 0; i < 100; i++) {
        stack_push(stack, i);
    }
    assert(stack->size == 100);
    assert(stack_peek(stack) == 99);
    
    for (int i = 99; i >= 0; i--) {
        assert(stack_pop(stack) == i);
    }
    
    stack_destroy(stack);
    printf("✓ test_dynamic_resizing passed\n");
}

void run_stack_tests() {
    printf("Running Stack Tests...\n");
    test_create_stack();
    test_push_and_peek();
    test_pop();
    test_is_empty();
    test_dynamic_resizing();
    printf("All Stack tests passed!\n\n");
}

int main() {
    run_stack_tests();
    return 0;
}