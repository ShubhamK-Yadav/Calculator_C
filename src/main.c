#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/validator.h"
#include "../include/tokeniser.h"
#include "../include/queue.h"

// TODO: Parse the expression in order of BODMAS.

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

int hasHigherOrEqualPrecedence(Stack *stack, char op) {
    if (isStackEmpty(stack)) return 0;

    return getPriority(peek(stack)->data.op) >= getPriority(op);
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
    return queue;
}

Queue *outputRPN(TokenStream *stream) {
    Stack *stack = createStack(stream->length);
    Queue *outputQueue = createQueue(stream->length);

    outputQueue = shuntingYard( stream, stack, outputQueue);
    /* Stack no longer needed */
    free(stack);

    /* printQueue(outputQueue); */
    return outputQueue;
}

Token calculate(int firstOperand, int secondOperand, char operator) {
    Token tmp;
    tmp.type = NUMBER;
    signed int result;

    switch (operator) {
        case ADD:
            result = firstOperand + secondOperand;
            tmp.data.nums = result;
            break;
        case SUBTRACT:
            result = firstOperand - secondOperand;
            tmp.data.nums = result;
            break;
        case MULTIPLY:
            result = firstOperand * secondOperand;
            tmp.data.nums = result;
            break;
        case DIVIDE:
            result = secondOperand / firstOperand;
            tmp.data.nums = result;
            break;
    }

    return tmp;
}

int postfixStackEvaluator(Queue *postFixQueue) {
    Stack *evaluatorStack = createStack(postFixQueue->capacity);

    while (!isQueueEmpty(postFixQueue)) {
        Token *curr = dequeue(postFixQueue);

        if (curr->type == NUMBER) {
            push(evaluatorStack, curr);
        } else if (curr->type == OPERATOR){
            int first = pop(evaluatorStack)->data.nums;
            int second = pop(evaluatorStack)->data.nums;
            char operator = curr->data.op;

            Token result = calculate(first, second, operator);
            push(evaluatorStack, &result);
        }
    }
    int result = pop(evaluatorStack)->data.nums;
    free(postFixQueue);
    free(evaluatorStack);
    return result;
}

int main() {
    char buffer[100];
    char *userInput = getInput(buffer, sizeof(buffer));
    TokenStream stream = tokeniseInput(userInput);
    int valid = checkSyntaxStructure(stream);

    if (valid) {
        printf("The expression is valid! \n");
        Queue *rpnQueue = outputRPN(&stream);
        int result = postfixStackEvaluator(rpnQueue);
        printf("Calculated result = %d \n", result);
    } else {
        printf("Invalid Expression! Please provide a valid expression (1+2-3) \n");
    }

    return 0;
}
