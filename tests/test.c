#include <stdio.h>
#include <assert.h>
#include "../include/tokeniser.h" 
#include "../include/validator.h"

enum TYPE {
    NUMBER = 1,
    OPERATOR = 2
};

void test_tokeniser() {
    TokenStream stream = tokeniseInput("1+2");
    assert(stream.length == 3);
    assert(stream.tokens[0].type == NUMBER);
    assert(stream.tokens[1].type == OPERATOR);    
    assert(stream.tokens[0].type == NUMBER);
}

int main() {
    test_tokeniser();
    printf("ALL TESTS PASSED! \n");
}
