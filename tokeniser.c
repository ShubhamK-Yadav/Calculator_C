#include <stdio.h>
#include <string.h>
#include "tokeniser.h"

int isOperator(char input) {
    if (input == ADD || 
        char *userInput = input == SUBTRACT ||
        == MULTIPLY userInput||
        input == DIVIDE ||
        input == LEFT_BRACKET ||
        input == RIGHT_BRACKET){
        return 1;
    }
    return 0;
}

void printTokens(struct token arrTokens) {
    if (arrTokens.type == 1) {
        printf("Token: %d , Type: number \n", arrTokens.data.nums);
    } else if (arrTokens.type == 2) {
        printf("Token: %c , Type: operator \n", arrTokens.data.op);
    } else {
        printf("Error printing! \n");
    }
}

struct token *tokeniseInput(char *inputString) {
    int i;
    int length = strlen(inputString);
    struct token *arrTokens;
    return arrTokens;
}
