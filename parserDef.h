#ifndef PARSER_DEF_H
#define PARSER_DEF_H

#include "setADT.h"

/// @brief Enum to determine wether pattern is Non-Terminal(NT) or Terminal(T).
typedef enum {NT, T} gtype;

/// @brief Used to store all the non-terminal patterns' first and follow sets, which'll both have same size, and also Visited boolean arrays to track wether the following have been visited or not.
typedef struct firstandfollow{
    SET* first;
    SET* follow;
    bool* firstVisited;
    bool* followVisited;
    int size;
}firstandfollow, *FirstAndFollow;

/// @brief contains a 2D - array of 52*57, as there are 52 non-terminals and 57 terminals, and each column represents a terminal and each row represents a non-terminal.
typedef struct  TABLE{
    int table[52][57];
}TABLE, *table;

typedef struct parseTree{

}parseTree;

/// @brief Patterns are generally our terminals and non-terminals, the differentiations being defined by enum gtype
typedef struct pattern{
    int val;
    gtype type;
}pattern, *PATTERN;

/// @brief Useful for defining parse rules of the grammar, which subdivides the rule into lhs and rhs, represented using struct pattern and its array respectively.
typedef struct rule{
    pattern lhs;
    PATTERN rhs;
    int rhslen;
}rule, *parseRule;

/// @brief struct GRAMMAR contains all the parse rules of LL(1) parser, and have been implemented using struct* rule.
typedef struct GRAMMAR{
    parseRule* rules;
    int ruleslen;
}*grammar, GRAMMAR;

#endif