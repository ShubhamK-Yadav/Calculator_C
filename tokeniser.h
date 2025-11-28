// Ensures header file is not included more than once.
#ifndef TOKENISER_H
#define TOKENISER_H

union tokenData {
    int nums;
    char op;
};

typedef struct token {
    int type;
    union tokenData data;
} Token;

enum Operator {
    ADD = '+',
    SUBTRACT = '-',
    MULTIPLY = '*',
    DIVIDE = '/',
    LEFT_BRACKET = '(',
    RIGHT_BRACKET = ')'
};

int isOperator(char input);
void printTokens(Token arrTokens);
struct token *tokeniseInput(char *inputString);

#endif
