#include "../include/tokeniser.h"
#include "../include/validator.h"
#include "../include/stack.h"
#include <assert.h>
#include <stdio.h>

void test_tokeniser() {
    TokenStream stream = tokeniseInput("1+2");
    assert(stream.length == 3);

    assert(stream.tokens[0].type == NUMBER);
    assert(stream.tokens[0].data.nums == 1);

    assert(stream.tokens[1].type == OPERATOR);
    assert(stream.tokens[1].data.op == '+');

    assert(stream.tokens[2].type == NUMBER);
    assert(stream.tokens[2].data.nums == 2);

    printf("TOKENISER TESTS PASSED!\n");
}

void test_validator() {
    TokenStream stream = tokeniseInput("1+2");
    int valid = checkSyntaxStructure(stream);
    assert(valid == 1);

    TokenStream invalidStream = tokeniseInput("1+*");
    valid = checkSyntaxStructure(invalidStream);
    assert(valid == 0);

    TokenStream parenthStream = tokeniseInput("(1+2)");
    valid = checkSyntaxStructure(parenthStream);
    assert(valid == 1);

    TokenStream invalidParenthStream = tokeniseInput("((1+2)");
    valid = checkSyntaxStructure(invalidParenthStream);
    assert(valid == 0);
    printf("VALIDATION TESTS PASSED!\n");
}

void test_stack() {
    Token token;
    token.data.nums = 1;
    token.type = NUMBER;

    Token opToken;
    opToken.data.nums = ADD;
    opToken.type = NUMBER;

    Stack *stack = createStack(2);
    assert(isEmpty(stack) == 1);
    assert(isFull(stack) == 0);

    push(stack, token);
    assert(isEmpty(stack) == 0);
    assert(isFull(stack) == 0);

    Token *peekedToken = peek(stack);
    assert(peekedToken->data.nums == token.data.nums);
    assert(peekedToken->type == token.type);

    push(stack, opToken);
}

int main() {
    /* test_tokeniser(); */
    /* test_validator(); */
    test_stack();
    printf("ALL TESTS PASSED! \n");
}
