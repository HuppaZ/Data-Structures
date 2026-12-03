#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queue.h"

Queue* queue_create() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (queue == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    queue->capacity = 4;
    queue->data = (int*)malloc(queue->capacity * sizeof(int));
    if (queue->data == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(queue);
        exit(EXIT_FAILURE);
    }
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    return queue;
}

void queue_enqueue(Queue* queue, int value) {
    if (queue == NULL) return;

    if (queue->size == queue->capacity) {
        int new_capacity = queue->capacity * 2;
        int* new_data = (int*)malloc(new_capacity * sizeof(int));
        if (new_data == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < queue->size; i++) {
            new_data[i] = queue->data[(queue->front + i) % queue->capacity];
        }
        free(queue->data);
        queue->data = new_data;
        queue->front = 0;
        queue->rear = queue->size - 1;
        queue->capacity = new_capacity;
    }

    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->data[queue->rear] = value;
    queue->size++;
}

int queue_dequeue(Queue* queue) {
    if (queue_is_empty(queue)) {
        fprintf(stderr, "Queue underflow\n");
        exit(EXIT_FAILURE);
    }
    int value = queue->data[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return value;
}

int queue_front(const Queue* queue) {
    if (queue_is_empty(queue)) {
        fprintf(stderr, "Queue is empty\n");
        exit(EXIT_FAILURE);
    }
    return queue->data[queue->front];
}

bool queue_is_empty(const Queue* queue) {
    return queue->size == 0;
}

bool queue_is_full(const Queue* queue) {
    return queue->size == queue->capacity;
}

void queue_destroy(Queue* queue) {
    if (queue == NULL) return;
    free(queue->data);
    free(queue);
}