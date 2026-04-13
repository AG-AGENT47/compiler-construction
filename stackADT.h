#ifndef STACK_ADT_H
#define STACK_ADT_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/// @brief Stack ADT implementation, which includes size and array of strings
typedef struct stack{
    int size;
    char ** data;
}stack, *Stack;

/**
 * Creates a new stack data structure.
 * 
 * @return a pointer to the newly created stack, or NULL if memory allocation fails
 */
Stack Stack_init(); 

/// @brief Pushes new elements to the stack
/// @param stack struct stack to which elements will be pushed
/// @param element char* string which will be inserted
/// @return true if successful, false if memory allocation fails
bool Stack_push(Stack stack, char* element); 

/// @brief Returns the last element added in the stack
/// @param stack struct stack whose top element will be returned
/// @return char* string which is on the top of the stack
char* Stack_top(Stack stack); 

/// @brief Removes the top element from the stack
/// @param stack struct stack whose top element will be removed
void Stack_pop(Stack stack); 

/// @brief Returns true if the stack is empty, false otherwise.
/// @param stack the stack to check
/// @return true if the stack is empty, false otherwise
bool Stack_isEmpty(Stack stack);

/// @brief Deallocates the stack from memory and all its elements as well
/// @param stack struct stack which will be deallocated
void Stack_dealloc(Stack stack); 

#endif