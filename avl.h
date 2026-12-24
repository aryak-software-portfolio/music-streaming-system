#ifndef AVL_H
#define AVL_H

#include "song.h"

typedef struct avl_node {
    Song *song;
    int height;
    struct avl_node *left;
    struct avl_node *right;
} AVLNode;

AVLNode* create_avl_node(Song *song); 
int get_height(AVLNode *node); 
int get_balance(AVLNode *node); 
AVLNode* rotate_left(AVLNode *root); 
AVLNode* rotate_right(AVLNode *root); 
AVLNode* insert_song_avl(AVLNode *root, Song *song); 
Song* search_song_avl(AVLNode *root, char *title);
void print_inorder_avl(AVLNode *root); 
void free_avl_tree(AVLNode *root); 

#endif