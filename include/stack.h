#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

/* Stack structure */
typedef struct {
    int* data;
    int top;
    int capacity;
    int size;
} Stack;

/* Function prototypes */
Stack* stack_create();
void stack_push(Stack* stack, int value);
int stack_pop(Stack* stack);
int stack_peek(const Stack* stack);
bool stack_is_empty(const Stack* stack);
bool stack_is_full(const Stack* stack);
void stack_destroy(Stack* stack);

#endif // STACK_H