#include <stdio.h>
#include <stdlib.h>
#include "../include/stack.h"
/* #include "../include/tokeniser.h" */

Stack *createStack(int capacity) {
    Stack *currStack = malloc(sizeof(Stack));

    /* No Stack then return NULL  */
    if (!currStack) return NULL;
    currStack->capacity = capacity;

    /* Top -1 == nothing in stack */
    currStack->top = -1;
    currStack->items = malloc(capacity * sizeof(Token));

    /* If there is no stack, free stack.items memory. */
    if (!currStack->items) {
        free(currStack->items);
        return NULL;
    }
    return currStack;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

int isFull(Stack *stack) {
    return stack->top == stack->capacity - 1;
}

int push(Stack *stack, Token token) {
    if (isFull(stack)) {
        printf("Stack is Full! Stack Overflow!");
        return 0;
    }

    // pre-increment because top value should increase before the item is returned
    stack->items[++stack->top] = token;
    return 1;
}

Token *pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty! Nothing to pop");
        return NULL;
    }

    // Return the indexed item but update top with top-- for new stack->top
    // item.
    return &stack->items[stack->top--];
}

Token *peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty! Nothing to peek");
        return NULL;
    }

    // Return the top of stack
    return &stack->items[stack->top];
}
