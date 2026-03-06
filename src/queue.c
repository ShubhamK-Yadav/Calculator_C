#include "../include/queue.h"
#include <stdio.h>
#include <stdlib.h>

Queue *createQueue(int capacity) {
    Queue *queue = malloc(sizeof(Queue));

    /* No queue then return NULL */
    if (!queue) return NULL;
    queue->capacity = capacity;

    queue->head = -1;
    queue->tail = -1;
    queue->items = malloc(capacity * sizeof(Token));

    /* If items is not initialised then free queue->items */
    if (!queue->items) {
        free(queue);
        return NULL;
    }

    return queue;
}

int printQueue(Queue *queue) {
    int i;

    if (isQueueEmpty(queue)) {
        printf("Empty queue! \n");
        return -1;
    }

    printf("Printing Queue (tail = %d): \n", queue->tail);
    for (i = queue->head; i <= queue->tail; i++) {
        Token *currToken = &queue->items[i];
        if (currToken->type == NUMBER) {
            printf("Token: %d , Type: Number \n", currToken->data.nums);
        } else if (currToken->type == OPERATOR) {
            printf("Token: %c , Type: Operator \n", currToken->data.op);
        } else {
            printf("Error printing! \n");
        }
    }
    return 1;
}

int isQueueEmpty(Queue *queue) {
    return queue->head == -1 || queue->head > queue->tail;
}

int isQueueFull(Queue *queue) {
    return queue->tail == queue->capacity - 1;
}

int enqueue(Queue *queue, Token *token) {
    if (isQueueFull(queue)) {
        printf("Queue is Full! Cannot add more \n");
        return 0;
    }

    if (isQueueEmpty(queue)) {
        ++queue->head;
    }
    queue->items[++queue->tail] = *token;
    return 1;
}

/* Dequeue pops item from the front of the queue. */
Token *dequeue(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Queue is Empty! Nothing to dequeue");
        return NULL;
    }

    return &queue->items[queue->head++];
}

Token *head(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Stack is empty! No head");
        return NULL;
    }
    return &queue->items[queue->head];
}

Token *tail(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Stack is empty! No tail");
        return NULL;
    }
    return &queue->items[queue->tail];
}
