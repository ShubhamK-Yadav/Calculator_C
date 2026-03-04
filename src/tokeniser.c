#include "../include/tokeniser.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Helper function: defines Operators (enum in header file)
 */
int isOperator(char input) {
    if (input == ADD || input == SUBTRACT || input == MULTIPLY ||
        input == DIVIDE || input == LEFT_BRACKET || input == RIGHT_BRACKET) {
        return 1;
    }
    return 0;
}

void printToken(Token *token) {
        if (token->type == NUMBER) {
            printf("Token: %d , Type: Number \n \n", token->data.nums);
        } else if (token->type == OPERATOR) {
            printf("Token: %c , Type: Operator \n \n", token->data.op);
        } else {
            printf("Error printing! \n");
        }
}

/*
 * Print tokens in the tokenStream whilst showing their type.
 */
void printAllTokens(TokenStream tokenStream) {
    int i;
    int len = tokenStream.length;

    for (i = 0; i < len; i++) {
        Token currToken = tokenStream.tokens[i];
        if (currToken.type == NUMBER) {
            printf("Token: %d , Type: Number \n", currToken.data.nums);
        } else if (currToken.type == OPERATOR) {
            printf("Token: %c , Type: Operator \n", currToken.data.op);
        } else {
            printf("Error printing! \n");
        }
    }
}

/* Given an input string, turn input into tokens */
TokenStream tokeniseInput(char *inputString) {
    int i;
    int length = strlen(inputString);
    TokenStream tokenStream;
    Token *arrTokens;

    arrTokens = malloc(length * sizeof(Token));
    int tokensIndex = 0;

    /* use buffer to form numbers from digit */
    char buffer[50];
    int bufferIndex = 0;

    for (i = 0; i < length; i++) {
        if (inputString[i] == ' ') {
            continue;
        }

        /* if current character is digit, skip the rest */
        if (isdigit(inputString[i])) {
            buffer[bufferIndex++] = inputString[i];
            continue;
        }

        /* if buffer not empty, turn buffer to number and add to tokens */
        if (bufferIndex > 0) {
            buffer[bufferIndex] = '\0';

            Token tmp;
            tmp.type = NUMBER;
            tmp.data.nums = atoi(buffer);
            arrTokens[tokensIndex++] = tmp;
            bufferIndex = 0;
        }

        /* if curr char is operator */
        if (isOperator(inputString[i])) {
            Token tmp;
            tmp.type = OPERATOR;
            tmp.data.op = inputString[i];
            arrTokens[tokensIndex++] = tmp;
        }
    }

    /* End of string, if buffer is not empty, tokenise it */
    if (bufferIndex > 0) {
        buffer[bufferIndex] = '\0';
        Token tmp;
        tmp.type = NUMBER;
        tmp.data.nums = atoi(buffer);
        arrTokens[tokensIndex++] = tmp;
    }
    tokenStream.tokens = arrTokens;
    tokenStream.length = tokensIndex;
    return tokenStream;
}
