#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/validator.h"
#include "../include/tokeniser.h"
#include "../include/queue.h"

// TODO: Parse the expression in order of BODMAS.
// TODO: Shunting Yard Algorithm with Reverse Polish Notation.

char *getInput(char *input, size_t size) {
    printf("Please provide an expression to calculate ('1+2+3'): \n");
    if (fgets(input, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input! \n");
        return NULL;
    }
    input[strcspn(input, "\n")] = '\0';
    return input;
}

/* Helper function to establish operator precedence through priority vals
 */
int getPriority(char op) {
    switch (op) {
        case MULTIPLY:
            return 4;
        case DIVIDE:
            return 3;
        case ADD:
            return 2;
        case SUBTRACT:
            return 1;
    }
    return 0;
}

/*  Shunting Yard Algorithm
    All numbers are immediately enqueued to the output queue.- When operator,
    if open parentheses push to stack but if closing parentheses then pop off
    the stack from stack in order of precedence and enqueue until matching open parentheses

    Parentheses are not added to the output queue

    Otherwise we compare the precedence of the current operator to the
    operator on top of the stack

    If the top of the stack has higher precedence,
    pop from stack and enqueue on the queue then push the current
    operator to the stack.
*/
int hasHigherOrEqualPrecedence(Stack *stack, char op) {
    if (isStackEmpty(stack)) return 0;

    return getPriority(peek(stack)->data.op) >= getPriority(op);
}

Queue *shuntingYard(TokenStream *stream, Stack *stack, Queue *queue) {
    Token *tokens = stream->tokens;
    int len = stream->length;

    for (int i = 0; i < len; i++) {
        Token *currToken = &tokens[i];

        /* If number, enqueue it immediately */
        if (currToken->type == NUMBER) {
            enqueue(queue, currToken);
            continue;
        }

        char op = currToken->data.op;

        /* If Left Bracket, push to stack */
        if (op == LEFT_BRACKET) {
            push(stack, currToken);
            continue;
        }

        /* If Right Bracket, pop until Left Bracket */
        if (op == RIGHT_BRACKET) {
              while (!isStackEmpty(stack) &&
                     peek(stack)->data.op != LEFT_BRACKET) {
                  enqueue(queue, pop(stack));
              }

              /* Discard '(' */
              if (!isStackEmpty(stack) &&
                  peek(stack)->data.op == LEFT_BRACKET) {

                  pop(stack);
              }
              continue;
        }

        /* If Operator otherwise, check higher precedence */
        while (!isStackEmpty(stack) &&
               getPriority(peek(stack)->data.op) >
               getPriority(op)) {
            enqueue(queue, pop(stack));
        }
        push(stack, currToken);
    }

    /* Clean up the stack after end of tokens */
    while (!isStackEmpty(stack)) {
        enqueue(queue, pop(stack));
    }

    printf("\n");
    printf("Final resulting stack and queue \n");
    printStack(stack);
    printf("\n");
    printQueue(queue);
    printf("\n");
    return queue;
}

Queue *outputRPN(TokenStream *stream) {

    Stack *stack = createStack(stream->length);
    Queue *outputQueue = createQueue(stream->length);

    shuntingYard( stream, stack, outputQueue);

    return NULL;
}

int main() {
    char buffer[100];
    char *userInput = getInput(buffer, sizeof(buffer));
    TokenStream stream = tokeniseInput(userInput);
    int valid = checkSyntaxStructure(stream);

    if (valid) {
        printf("The expression is valid! \n");
        outputRPN(&stream);
    } else {
        printf("Invalid Expression! Please provide a valid expression (1+2-3) \n");
    }

    return 0;
}
