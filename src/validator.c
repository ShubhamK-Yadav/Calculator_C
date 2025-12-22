// NOTE:
// Layer 1 — Syntax structure
// No two numbers in a row without an operator
// No two operators in a row (except unary minus)
// Expression cannot start with invalid operators
// Expression cannot end with an operator (except right paren)

// NOTE:
// Layer 2 — Parentheses
// Balanced
// No )(
// No (* or /(
// No ())( patterns

// NOTE:
// Layer 3 — Semantic validation (after parsing)
// Division by zero (only meaningful in AST or RPN stage)
// Splitting these avoids giant functions and reduces bug density.

#include "../include/tokeniser.h"
#include "../include/validator.h"

// syntax structure
int checkSyntaxStructure(Token *tokens, int tokenIndex) {
    int i;
    
    if (tokens[0].type != 0 && tokens[0].data.op != '(') {
        return 0;
    }

    for (i = 1; i < tokenIndex; i++) {
        // if consecutive tokens are nums 
        if (tokens[i].type == 0 && tokens[i-1].type == 0) {
            return 0;
        }
        
        // if consecutive tokens are ops then they should be "((" or "))"
        if (tokens[i].type == 1 && tokens[i-1].type == 1) {
            if ((tokens[i].data.op != '(' && tokens[i-1].data.op != '(') ||
                (tokens[i].data.op != ')' && tokens[i-1].data.op != ')')) {
                return 0;
            }
        }

    }
}
