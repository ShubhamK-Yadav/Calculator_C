// TODO: Funcs:
// 1. int(malloc array)
// 2. full (capacity - if full, do not allow more)
// 3. top (lets you add and remove from the stack)
// 4. push (push to top of the stack)
// 5. pop (pop from the top of the stack)
// 6. isempty
#ifndef STACK_H
#define STACK_H

#include "../include/tokeniser.h"

typedef struct stack {
    Token *items;
    int top;
    int capacity;
} Stack ;

Stack *createStack(int capacity);
int isEmpty(Stack *stack);
int isFull(Stack *stack);
int push(Stack *stack, Token token);
Token *pop(Stack *stack);
Token *peek(Stack *stack);
#endif
