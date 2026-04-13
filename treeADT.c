#include "treeADT.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

/**
 * @brief Create a tree node object
 *
 * @return pointer to created node
 */

tree_node *create_tree_node() {
    tree_node *node = (tree_node *)malloc(sizeof(tree_node));
    return node;
}

/**
 * @brief Add the child as rightmost_child to given node
 *
 */

void add_child(tree_node *parent, tree_node *child) {
}

tree_node *delete_child(tree_node *parent, tree_node *prev, tree_node *child) {

}

tree_node *get_nth_child(tree_node *root, int n){
    
}