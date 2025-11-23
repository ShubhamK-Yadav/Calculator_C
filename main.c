#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// TODO: Create a true calculator:
// Tasks:
// 1. Temporary local arrays within functions returned

// should have the actual number or character and its type
union tokenData {
    int nums;
    char op;
};

struct token {
    union tokenData data;
    int type;
};

enum Operator {
    ADD = '+',
    SUBTRACT = '-',
    MULTIPLY = '*',
    DIVIDE = '/',
    LEFT_BRACKET = '(',
    RIGHT_BRACKET = ')'
};

int isOperator(char input) {
    if (input == ADD || 
        input == SUBTRACT ||
        input == MULTIPLY ||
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

char *getInput(char *input, size_t size) {
    printf("Please an expression to calculate ('1+2+3'): \n");
    if (fgets(input, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input! \n");
        return NULL;
    }
    input[strcspn(input, "\n")] = '\0';
    return input;
}

int checkValidTokens(int indexNums, int indexOps) {
    // at least two numbers and one operator
    if (indexNums > 1 && indexOps > 0)
        return 1;
    return 0;
}

void calcResult() {

}

struct token *tokeniseInput(char *inputString) {
    // number if followed by operator, a, whitespace or end of input
    // if the curr char is nums, add to some array nums.
    // else, add operator to another array ops.
    int i;
    int length = strlen(inputString);

    struct token *arrTokens;
    arrTokens = malloc(length * sizeof(struct token));
    int tokensIndex = 0;
    
    char buffer[50];
    int bufferIndex = 0;

    for(i = 0; i < length; i++) {
        if (isdigit(inputString[i])) {
            // store numbers 
            buffer[bufferIndex++] = inputString[i];
            continue; // if char is a digit, then add to buffer and skip the following
        }

        // if char is not digit and buffer not empty, add buffer to tokens
        if (bufferIndex > 0) {
            buffer[bufferIndex] = '\0';
            
            struct token temp;
            temp.type = 1;
            temp.data.nums = atoi(buffer);
            
            arrTokens[tokensIndex++] = temp;
            bufferIndex = 0;
        }
        
        if (inputString[i] == ' ')
            continue;

        struct token temp;
        temp.type = 2;
        temp.data.op = inputString[i];
        arrTokens[tokensIndex++] = temp;
    }

    if (bufferIndex > 0) {
        buffer[bufferIndex] = '\0';
        struct token temp;
        temp.type = 1;
        temp.data.nums = atoi(buffer);

        arrTokens[tokensIndex++] = temp;
    }
    
    int k;
    for (k = 0; k < tokensIndex; k++) {
        printTokens(arrTokens[k]);
    }
    return arrTokens;
}

int main() {
    char buffer[100];
    char *userInput = getInput(buffer, sizeof(buffer));
    struct token *tokensStruct = tokeniseInput(userInput);

    // if (tokensStruct.numbers == NULL || tokensStruct.operations == NULL)
    //     fprintf(stderr, "Error: Could not read input");
    
    // showResult();
    return 0;
}
