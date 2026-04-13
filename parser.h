#ifndef PARSER_H
#define PARSER_H

#include "parserDef.h"
#include "setADT.h"

/// @brief Prints the grammar read from the file in a more human-readable format.
/// @param g struct *GRAMMAR which contains the grammar rules.
/// @param terminal struct *set containing the grammar terminals.
/// @param non_terminal struct *set containing the grammar non-terminals.
void printGrammar(grammar g, SET terminal, SET non_terminal);

/// @brief Reads the grammar file, and uses terminal and non-terminal set to parse the grammar and store in short hand
/// @param terminal struct *set to give the position of terminals of the grammar
/// @param nonterminal struct *set to give the position of non-terminals of the grammar
/// @return struct *GRAMMAR is returned containing the grammar defined by Language Specification
grammar readFiles(SET terminal, SET nonterminal);

/// @brief Takes as input grammar and returns the corresponding First and Follow Sets for all the non-terminals of the grammar
/// @param G struct* GRAMMAR whose First and Follow Sets are required
/// @param terminal struct *set to give the position of terminals of the grammar
/// @param nonterminal struct *set to give the position of non-terminals of the grammar
/// @return struct *FirstAndFollow which contains the First and Follow of all the non-terminals of the grammar
FirstAndFollow ComputeFirstAndFollowSets(grammar G, SET terminal, SET nonterminal);

/// @brief Finds the first of non-terminals of the grammar and does this in a recursive manner
/// @param p struct pattern which contains the non-terminals of the grammar whose first need to be computed
/// @param g struct* GRAMMAR which contains the rules of the grammar, useful for finding first
/// @param terminal set of terminals which will be filled in the set of set in FirstAndFollow 
/// @param sets struct *firstandfollow to be populated
/// @return returns struct* set which is first of the pattern p 
SET findFirst(pattern p, grammar g, SET terminal, FirstAndFollow sets);

/// @brief Takes the pattern as input and returns list of rules containing the pattern in the RHS
/// @param p struct pattern which is a non-terminal and needs to be found is RHS of the grammar
/// @param g struct *GRAMMAR which has the rules of the grammar
/// @return int* array of rule no. in grammar which have p in rhs
int* patternInRhs(pattern p, grammar g);

/// @brief Finds the first of non-terminals of the grammar and does this in a recursive manner
/// @param p struct pattern which contains the non-terminals of the grammar whose first need to be computed
/// @param g struct* GRAMMAR which contains the rules of the grammar, useful for finding first
/// @param terminal set of terminals which will be filled in the set of set in FirstAndFollow 
/// @param sets struct *firstandfollow to be populated
/// @return struct *set which is follow for pattern p
SET findFollow(pattern p, grammar g, SET terminal, FirstAndFollow sets);

/// @brief Takes the pattern as input and returns list of rules containing the pattern in the LHS
/// @param p struct pattern which is a non-terminal and needs to be found is LHS of the grammar
/// @param g struct *GRAMMAR which has the rules of the grammar
/// @return int* array of rule no. in grammar which have p in LHS
int* patternInLhs(pattern p, grammar g);

/// @brief Takes intput of grammar and First and Follow sets of the non-terminals and returns Parse Table
/// @param F struct* firstandfollow, used to determine rules for filling in Parse Table
/// @param terminal stuct* set containing terminals, used for parsing first and follow rules
/// @param g struct* GRAMMAR containing grammar rules
/// @return struct *TABLE which contains the rules for parsing input and generating parse tree
table createParseTable(FirstAndFollow F, SET terminal, grammar g);

/// @brief 
/// @param testcaseFile 
/// @param T 
/// @return 
parseTree parseInputSourceCode(char* testcaseFile, table T);

/// @brief 
/// @param PT 
/// @param outfile 
void printParseTree(parseTree PT, char* outfile);

/// @brief Deallocates memory allocated to struct* GRAMMAR
/// @param g struct* GRAMMAR
void deallocGrammar(grammar g);

/// @brief Deallocates struct* firstandfollow and free memory
/// @param faf struct* firstandfollow
void deallocFirstAndFollow(FirstAndFollow faf);

#endif