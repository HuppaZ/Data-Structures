#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* Queue structure */
typedef struct {
    int* data;
    int front;
    int rear;
    int size;
    int capacity;
} Queue;

/* Function prototypes */
Queue* queue_create();
void queue_enqueue(Queue* queue, int value);
int queue_dequeue(Queue* queue);
int queue_front(const Queue* queue);
bool queue_is_empty(const Queue* queue);
bool queue_is_full(const Queue* queue);
void queue_destroy(Queue* queue);

#endif // QUEUE_H