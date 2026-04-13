#ifndef LEXER_H
#define LEXER_H

#include "lexerDef.h"
#include <stdio.h>

/// @brief Reads the code file, and returns the name of the file containing the tokenized code.
/// @param fp FILE* containing the code to be tokenized
/// @param terminal struct* set containing the terminals used in the code
/// @param lexeme struct* set is an empty set which will be filled with the lexemes
/// @param st struct* SymbolTable is an empty struct which will be filled for lookups
/// @return name of the file containing the tokenized code
char* getStream(char* codefile, SET terminal, char* lexeme, symbolTable st);

/// @brief Takes the name of the file containing code as well as the filename to contain the no_comments code
/// @param withCommentFile char* file containing the code with comments
/// @param no_comment_file char* filename to contain the no_comments code
void remove_comments(char *withCommentFile, char *no_comment_file);

/// @brief initializes a twin buffer with selector, start Selector, moving and start pointer to 0 and returns a pointer to it
/// @return struct* TwinBuffer
twinBuffer init_twinBuffer(FILE* fp);

/// @brief Takes the twin buffer and fills the array, depending on value of selector. It also checks the fact that if start Selector and the selector have different value, then both the buffers have been filled and returns an error.
/// @param tb struct* TwinBuffer to be filled with code characters
/// @param fp FILE* fp containing the code to be tokenized
void fillBuffer (twinBuffer tb, FILE* fp);

/// @brief Make an entry to symbol table, where it enters the entry number, lexeme, token and line no, all referred from set to make it lightweight
/// @param st struct* SymbolTable 
/// @param entryNum int
/// @param lex int
/// @param token int
/// @param lineNo int
void insertSymbolTableEntry (symbolTable st, int entryNum, int lex, int token, int lineNo);

/// @brief Populates the symbol table to act as a lookup table by filling all the keywords in it and setting entry numbeer and line number to -1
/// @param lookup_table struct* SymbolTable
/// @param terminal struct* set
/// @param lexeme struct* set
void populate_lookup_table(symbolTable lookup_table, SET terminal, char* lexeme);

/// @brief 
/// @param B 
/// @param fp 
/// @param lineNo 
/// @param tokSET 
/// @param lexSET 
/// @return 
tokenInfo getNextToken(twinBuffer B, FILE *fp, FILE* fout, int* lineNo, SET tokSET, char* lexSET, symbolTable st);

symbolTable init_SymbolTable();

#endif