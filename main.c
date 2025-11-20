#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// TODO: Create a true calculator:
// Tasks:
// 1. Temporary local arrays within functions returned

// should have the actual number or character and its type
struct tokens {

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

char *getInput(char *input, size_t size) {
    printf("Please an expression to calculate ('1+2+3'): ");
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

char *tokeniseInput(char *inputString) {
    // number if followed by operator, a, whitespace or end of input
    // if the curr char is nums, add to some array nums.
    // else, add operator to another array ops.
    int i;
    int j = 0;
    int length = strlen(inputString);

    char *tokens;
    tokens = malloc(length * sizeof(char));

    for(i = 0; i < length; i++) {
        if (isdigit(inputString[i])) {
            // store numbers as 
            
        }
    } 
    
    if (bufferIndex > 0) {
        buffer[bufferIndex] = '\0';
        nums[numsIndex++]= atoi(buffer);  // atoi converts string to int (ASCII to int)
    }

    // use numsIndex since it is at the last index already.
    // prevents reading the full length which is not utilised.
    for (j = 0; j < numsIndex; j++) {
        printf("Number: %d \n", nums[j]);
    }

    for (k = 0; k < opIndex; k++) {
        printf("Operators: %c \n", op[k]);
    }
    
    inputTokenised.numbers = nums;
    inputTokenised.operations = op;
    return inputTokenised;
}

int main() {
    char buffer[100];
    char *userInput = getInput(buffer, sizeof(buffer));
    struct tokens tokensStruct = tokeniseInput(userInput);

    if (tokensStruct.numbers == NULL || tokensStruct.operations == NULL)
        fprintf(stderr, "Error: Could not read input");
    
    // showResult();
    return 0;
}
