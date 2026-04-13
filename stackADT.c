#include "stackADT.h"

Stack Stack_init(){
    Stack stack = (Stack) malloc(sizeof(struct stack));
    if (stack == NULL) {
        return NULL;
    }
    stack->size = 0;
    stack->data = NULL;
    return stack;
}

bool Stack_push(Stack stack, char* element){
    if (stack == NULL || element == NULL) {
        return false;
    }
    stack->data = (char**) realloc(stack->data, (stack->size + 1) * sizeof(char*));
    if (stack->data == NULL) {
        return false;
    }
    stack->data[stack->size] = element;
    stack->size++;
    return true;
}

char* Stack_top(Stack stack){
    if (stack == NULL || stack->size == 0) {
        return NULL;
    }
    return stack->data[stack->size - 1];
}

void Stack_pop(Stack stack){
    if (stack == NULL || stack->size == 0) {
        return;
    }
    free(stack->data[stack->size - 1]);
    stack->data = (char**) realloc(stack->data, (stack->size - 1) * sizeof(char*));
    stack->size--;
}

bool Stack_isEmpty(Stack stack) {
    return stack->size == 0;
}

void Stack_dealloc(Stack stack){
    for(int i = 0; i < stack->size;i++) {
        free(stack->data[i]);
    }
    free(stack->data);
    free(stack);
}