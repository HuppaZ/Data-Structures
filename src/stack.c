#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

Stack* stack_create() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    stack->capacity = 4;
    stack->data = (int*)malloc(stack->capacity * sizeof(int));
    if (stack->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(stack);
        exit(EXIT_FAILURE);
    }
    stack->top = -1;
    stack->size = 0;
    return stack;
}

void stack_push(Stack* stack, int value) {
    if (stack == NULL) return;
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        stack->data = (int*)realloc(stack->data, stack->capacity * sizeof(int));
        if (stack->data == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
    stack->top++;
    stack->data[stack->top] = value;
    stack->size++;
}

int stack_pop(Stack* stack) {
    if (stack_is_empty(stack)) {
        fprintf(stderr, "Stack underflow\n");
        exit(EXIT_FAILURE);
    }
    int value = stack->data[stack->top];
    stack->top--;
    stack->size--;
    return value;
}

int stack_peek(const Stack* stack) {
    if (stack_is_empty(stack)) {
        fprintf(stderr, "Stack is empty\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top];
}

bool stack_is_empty(const Stack* stack) {
    return stack->size == 0;
}

bool stack_is_full(const Stack* stack) {
    return stack->size == stack->capacity;
}

void stack_destroy(Stack* stack) {
    if (stack == NULL) return;
    free(stack->data);
    free(stack);
}