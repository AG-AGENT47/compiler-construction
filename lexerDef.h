#ifndef LEXER_DEF_H
#define LEXER_DEF_H

#include "setADT.h"

/// @brief Contains entry number(will be -1 for keywords), token number from set, lexeme number from set, line number
typedef struct symbolTable{
    int *entryNo;
    int *tk;
    int *lx;
    int *ln;
    int count;
}*symbolTable, SymbolTable;

/// @brief Two buffers of size 256, a selector var(0/1), start pointer st, moving ptr mv, start selector stSltr(mv and start maybe in separate buffers, to diff we use this) 
typedef struct twinBuffer{
    char arr1[256];
    char arr2[256];
    int sltr; // selector between arrays
    int st; // start
    int mv; // moving pointer
    int stSltr;
}*twinBuffer, TwinBuffer;

/// @brief token name as string, the value of lexeme, the line number. Example, token = "TK_AND" ,lex ="and"
typedef struct tokenInfo{
    str token; 
    str lex;
    int lineno;
}*tokenInfo, TokenInfo;

#endif