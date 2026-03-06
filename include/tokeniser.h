// Ensures header file is not included more than once.
#ifndef TOKENISER_H
#define TOKENISER_H

typedef enum {
    NUMBER,
    OPERATOR
} TokenType;

union tokenData {
    char op;
    signed int nums;
};

typedef struct token {
    TokenType type;
    union tokenData data;
} Token;

typedef struct tokenStream {
    struct token *tokens;
    int length;
} TokenStream;

enum Operator {
    ADD = '+',
    SUBTRACT = '-',
    MULTIPLY = '*',
    DIVIDE = '/',
    LEFT_BRACKET = '(',
    RIGHT_BRACKET = ')'
};

int isOperator(char input);
void printToken(Token *token);
void printAllTokens(TokenStream tokenStream);
TokenStream tokeniseInput(char *inputString);

#endif
