#include "../include/validator.h"
#include "../include/tokeniser.h"

/* Helper functions */
int isLeftParenth(Token token) {
    return token.type == OPERATOR && token.data.op == LEFT_BRACKET;
}

int isRightParenth(Token token) {
    return token.type == OPERATOR && token.data.op == RIGHT_BRACKET;
}

int isBinaryOperator(Token token) {
    return (token.type == OPERATOR &&
            token.data.op != LEFT_BRACKET &&
            token.data.op != RIGHT_BRACKET);
}

/*
 * Use expectValue and parenthCount to evaluate syntax.
 * expectValue tracks what the next token should be.
 * e.g: if first token was a num, next token should be a op
 *
 * parenthCount tracks '(' and counts ')' to see if they match.
 */
int checkSyntaxStructure(TokenStream stream) {
    int len = stream.length;
    if (len == 0) return 0;


    int expectedValue = 1; // Start by expecting a number or '(', 1 = Num, 0 = Op
    int parenthCount = 0; // increments when '(' found to match with ')'
    int i;

    for(i = 0; i < len; i++) {
        Token currToken = stream.tokens[i];

        if (expectedValue) {
            if (currToken.type == NUMBER) {
                expectedValue = 0;  // expect an operator
            }
            else if (isLeftParenth(currToken)) {
                parenthCount++;
            }
            else {
                return 0; // error: shouldn't be anything else
            }
        }
        else {
            if (isRightParenth(currToken)) {
                parenthCount--;
                if (parenthCount < 0) return 0;  // too many ')'
            }
            else if (isBinaryOperator(currToken)) {
                expectedValue = 1;
            }
            else {
                return 0; // error: shouldn't be anything else
            }
        }
    }

    if (expectedValue || parenthCount != 0) {
        return 0;
    }
    return 1;
}
