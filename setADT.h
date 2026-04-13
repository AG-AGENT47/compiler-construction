#ifndef SET_ADT_H
#define SET_ADT_H

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/// @brief Created a string like structure with lenght parameter to simplify later functionality
typedef struct string{
    int len;
    char* data;
}str;

/// @brief Set ADT which will allow us to have various set like functionalities where we create a set of strings
typedef struct set
{
    int length;
    str* arr;
}set, *SET;


/// @brief Initialize a set of size 0 and return a pointer to it
/// @return Pointer to a set of length 0
SET SET_init();

/// @brief Looks for the given char* string in set, and return its index
/// @param s struct *set where we are looking for val
/// @param val char* string which is to be looked for
/// @return Index of val if present, otherwise -1
int SET_find_elem(SET s, char* val);

/// @brief Removes given element from set, if absent, nothing happens
/// @param s struct *set to have a value removed
/// @param val char* string to be removed
/// @return returns struct* set with val removed
SET SET_remove_elem(SET s, char* val);

/// @brief Allows addition of an element to set, if its not already present, otherwise does nothing
/// @param s struct *set to have a value added to
/// @param val char* string to be added
void SET_add_elem(SET s, char* val);

/// @brief Returns the union of two set 
/// @param first struct *set 1
/// @param second struct *set 2
/// @return A union of set 1 and set 2
SET SET_union(SET first, SET second);

/// @brief Returns the intersection of two set 
/// @param first struct *set 1
/// @param second struct *set 2
/// @return A intersection of set 1 and set 2
SET SET_intersection(SET first, SET second);

/// @brief Returns Boolean value based on wether set 1 is superset of set 2
/// @param first struct *set 1
/// @param second struct *set 2
/// @return True or False based on wether the set 1 is superset of set 2
bool is_superSET(SET first, SET second);

/// @brief Deallocated all the space alloted to set s
/// @param s struct *set to be freed from memory
void SET_dealloc(SET s);

/// @brief 
/// @param s 
/// @return 
SET SET_copy(SET s);

/// @brief Prints all the elements of the set
/// @param s struct *set to be printed
void SET_print(SET s);

#endif