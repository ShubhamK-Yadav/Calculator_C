#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// TODO: Create a true calculator:
// Tasks:
// 1. Check parentheses -> invalid if )(), etc

// should have the actual number or character and its type
union tokenData {
    int nums;
    char op;
};

struct token {
    int type;
    union tokenData data;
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

int countNumsAndOps(struct token *tokens, int tokensIndex) {
    int countNums = 0;
    int countOps = 0;

    int k;
    for (k = 0; k < tokensIndex; k++) {
        if (tokens->type == 1) {
            countNums++;
        } else if (tokens->type == 2) {
            countOps++;
        }
    }

    if (countOps >= countNums)
        return 0;
    return 1;
}

int validParentheses(struct token *tokens, int tokensIndex) {
    // check if the parentheses are valid
    // use stack?
}

int validateTokens(struct token *tokens, int tokensIndex) {
    // check for irregular expressions, 1++2, numbers with no ops
    // division by 0
    // invalid brackets
    if (countNumsAndOps(tokens, tokensIndex) == 0)
        return 0;

    return 1;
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
        
        // if there is whitespace, skip it
        if (inputString[i] == ' ')
            continue;
        
        // operator found
        if (isOperator(inputString[i])){
            struct token temp;
            temp.type = 2;
            temp.data.op = inputString[i];
            arrTokens[tokensIndex++] = temp;
        }
    }

    if (bufferIndex > 0) {
        buffer[bufferIndex] = '\0';
        struct token temp;
        temp.type = 1;
        temp.data.nums = atoi(buffer);

        arrTokens[tokensIndex++] = temp;
    }
    
    if (validateTokens(arrTokens, tokensIndex) == 0) {
        struct token *temp;
        return temp;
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
