#include "../include/tokeniser.h"
#include "../include/validator.h"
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

int main() {
    test_tokeniser();
    test_validator();
    printf("ALL TESTS PASSED! \n");
}
