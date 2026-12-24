#ifndef BST_H
#define BST_H

#include "song.h"

typedef struct bst_node {
    Song *song;
    struct bst_node *left;
    struct bst_node *right;
} BSTNode;

BSTNode* insert_song(BSTNode *root, Song *song);
Song* search_song(BSTNode *root, char *title);
void print_inorder(BSTNode *root);
int height(BSTNode *root); 
void free_tree(BSTNode *root);

#endif
