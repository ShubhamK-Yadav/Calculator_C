#ifndef QUEUE_H
#define QUEUE_H

#include "../include/tokeniser.h"
#include "stack.h"

typedef struct queue {
    int capacity;
    int head;
    int tail;
    Token *items;
} Queue;

Queue *createQueue(int capacity);
int printQueue(Queue *queue);
int isQueueEmpty(Queue *queue);
int isQueueFull(Queue *queue);
int enqueue(Queue *queue, Token *token);
Token *dequeue(Queue *queue);
Token *head(Queue *queue);
Token *tail(Queue *queue);
#endif // QUEUE_H
