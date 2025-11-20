#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// INFO: How to ensure the order of operations.
// Form a linked list from the tokens of nums and ops.
// Linked list: Val, val, op, next (using the tokens)
// Produce result: go through linked list computing res.
//

// TODO: Create a true calculator:
// Tasks:
// 3. Perform the operations and produce outputs.
//
// WARN: How to handle invalid inputs? "12+a" or "12+34+a"
// Just return invalid
// Len of nums array is at least 2 and op is at least 1

enum Operator {
    ADD = '+',
    SUBTRACT = '-',
    MULTIPLY = '*',
    DIVIDE = '/'
};

struct tokens {
    int *numbers;
    char *operations;
};

char *getInput(char *input, size_t size) {
    printf("Please an expression to calculate ('1+2+3'): ");
    if (fgets(input, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input! \n");
        return NULL;
    }
    input[strcspn(input, "\n")] = '\0';
    printf("You entered: %s\n", input);
    return input;
}

int isOperator(char input) {
    if (input == ADD || 
        input == SUBTRACT ||
        input == MULTIPLY ||
        input == DIVIDE){
        return 1;
    }
    return 0;

}

int checkValidTokens(struct tokens *inputTokens, int indexNums, int indexOps) {
    // at least two numbers and one operator
    if (indexNums > 1 && indexOps > 0)
        return 1;
    return 0;
}

void calcResult() {

}

struct tokens tokeniseInput(char *inputString) {
    // tokenise the numbers and operators.
    // if the curr char is nums, add to some array nums.
    // else, add operator to another array ops.
    struct tokens inputTokenised;
    int i;
    int length = strlen(inputString);

    int nums[length];
    int numsIndex = 0;

    char op[50];
    int opIndex = 0;

    char buffer[50];
    int bufferIndex = 0;

    int j;
    int k;
    
    for(i = 0; i < length; i++) {
        if (isdigit(inputString[i])) {
            printf("Current digit: %c \n", inputString[i]);
            buffer[bufferIndex++] = inputString[i];

            for (j = 0; j < bufferIndex; j++) {
                printf("Buffer[%d]: %c \n", j, buffer[j]);
            }
        } else if (isOperator(inputString[i])) {
            printf("Current operator: %c \n", inputString[i]);
            // null terminate tells pc where the string ends so it does not try to read beyond it.
            // bufferIndex is then reset so we overwrite the same area of memory and use null terminate to say when it ends.
            buffer[bufferIndex] = '\0'; // null terminate buffer before atoi()
            nums[numsIndex++]= atoi(buffer);
            bufferIndex = 0;
            op[opIndex++] = inputString[i];
        } else {
            fprintf(stderr, "Error invalid input found: %c \n", inputString[i]);
            return inputTokenised;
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
