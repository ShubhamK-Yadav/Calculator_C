// NOTE:

// NOTE:
// Layer 3 — Semantic validation (after parsing)
// Division by zero (only meaningful in AST or RPN stage)
// Splitting these avoids giant functions and reduces bug density.

#include "../include/validator.h"
#include "../include/tokeniser.h"

enum DATATYPE { NUMBER = 0, OPERATOR = 1 };

/* Check syntax structure:
 * No two nums or ops in a row
 * No two operators in a row
 * Expression cannot start with invalid operators
 * Expression cannot end with an operator (except right paren)
 */
int checkSyntaxStructure(Token *tokens, int length) {
    int i;

    // if first token is not a number or not '('
    if (tokens[0].type != NUMBER && tokens[0].data.op != '(') {
        return 0;
    }

    // if last token is not a number or not ')'
    if (tokens[length - 1].type != NUMBER && tokens[length - 1].data.op != ')') {
        return 0;
    }

    // check consecutive tokens: if both are same type and not '((' or '))' return 0
    for (i = 1; i < length; i++) {
        if (tokens[i].type == tokens[i - 1].type) {
            if ((tokens[i].data.op != '(' && tokens[i - 1].data.op != '(') ||
                (tokens[i].data.op != ')' && tokens[i - 1].data.op != ')')) {
                return 0;
            }
        }
    }
    return 1;
}


/* Balanced Parentheses:
 * No )(
 * No (* or /(
 * No ())( patterns
*/
int checkParentheses(Token *tokens, int length)
