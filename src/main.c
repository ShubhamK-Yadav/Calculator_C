#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/validator.h"
#include "../include/tokeniser.h"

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

// FLAW: Parentheses breaks the entire logic. No crash but breaks it.
int calcResult(TokenStream *stream) {
    int i;
    int len = stream->length;

    // Valid exp: "1+2"
    for (i = 0; i < len; i++) {
        Token currToken = stream->tokens[i];

        if (currToken.type == OPERATOR) {
            // Use pointers instead of copies of tokens.]
            Token *prevToken = &stream->tokens[i - 1];
            Token *nextToken = &stream->tokens[i+1];
            unsigned int value;

            switch (currToken.data.op){
            case ADD:
                value = prevToken->data.nums + nextToken->data.nums;
                nextToken->data.nums = value;
                break;
            case SUBTRACT:
                value = prevToken->data.nums - nextToken->data.nums;
                nextToken->data.nums = value;
                break;
            case MULTIPLY:
                value = prevToken->data.nums * nextToken->data.nums;
                nextToken->data.nums = value;
                break;
            case DIVIDE:
                value = prevToken->data.nums / nextToken->data.nums;
                nextToken->data.nums = value;
                break;
            }
            printf("Next Token value: %d \n", nextToken->data.nums);
        }
    }
    return stream->tokens[len-1].data.nums;
}

int main() {
    char buffer[100];
    char *userInput = getInput(buffer, sizeof(buffer));
    TokenStream stream = tokeniseInput(userInput);
    int valid = checkSyntaxStructure(stream);

    if (valid) {
        printf("The expression is valid! \n");
        int result = calcResult(&stream);

        printf("Result: %d \n", result);
    } else {
        printf("Invalid Expression! Please provide a valid expression (1+2-3) \n");
    }

    return 0;
}
