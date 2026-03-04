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
      free(currStack);
        return NULL;
    }
    return currStack;
}

int printStack(Stack *stack) {
    int i = 0;

    if (isStackEmpty(stack)) {
        printf("Empty stack! \n");
        return 0;
    }

    printf("Printing Stack (top = %d): \n", stack->top);
    for (i = 0; i <= stack->top; i++) {
        Token *currToken = &stack->items[i];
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

int isStackEmpty(Stack *stack) {
    return stack->top == -1;
}

int isStackFull(Stack *stack) {
    return stack->top == stack->capacity - 1;
}

int push(Stack *stack, Token *token) {
    if (isStackFull(stack)) {
        printf("Stack is Full! Stack Overflow!");
        return 0;
    }

    // pre-increment because top value should increase before the item is returned
    stack->items[++stack->top] = *token;
    /* printf("Token pushed to the Stack! \n"); */
    /* printToken(token); */
    return 1;
}

Token *pop(Stack *stack) {
    if (isStackEmpty(stack)) {
        printf("Stack is Empty! Nothing to pop");
        return NULL;
    }

    // Return the indexed item but update top with top-- for new stack->top
    // item.
    printf("Popping Token from Stack! Token: %c \n", peek(stack)->data.op);
    return &stack->items[stack->top--];
}

Token *peek(Stack *stack) {
    if (isStackEmpty(stack)) {
        printf("Stack is Empty! Nothing to peek");
        return NULL;
    }

    // Return the top of stack
    return &stack->items[stack->top];
}
