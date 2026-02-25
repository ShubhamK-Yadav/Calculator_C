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
#ifndef VALIDATOR_H
#define VALIDATOR_H
#include "tokeniser.h"

int isLeftParenth(Token token);
int isRightParenth(Token token);
int isBinaryOperator(Token token);
int checkSyntaxStructure(TokenStream stream);
#endif
