/*
COP3502 CS1 - Summer 2026
Programming Assignment 3: New Features to the Music App
File 2: avl.c
Arya Kamat
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "avl.h"

// Small helper function that returns the larger of two ints
static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* create_avl_node(Song *song) {
    if (song == NULL) {
        return NULL;
    }

    AVLNode *newNode = malloc(sizeof(AVLNode));
    if (newNode == NULL) {
        return NULL;
    }

    newNode->song = copy_song(song);
    if (newNode->song == NULL) {
        // Does not leak the node if copy_song fails
        free(newNode);
        return NULL;
    }

    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 0; // A brand new node is a leaf, so its height is 0

    return newNode;
}

int get_height(AVLNode *node) {
    if (node == NULL) {
        return -1; // An empty subtree has height -1
    }
    return node->height;
}

int get_balance(AVLNode *node) {
    if (node == NULL) {
        return 0;
    }
    return get_height(node->left) - get_height(node->right);
}

AVLNode* rotate_left(AVLNode *root) {
    if (root == NULL || root->right == NULL) {
        return root;
    }

    AVLNode *newRoot = root->right;
    AVLNode *transferred = newRoot->left;

    // Performs rotation
    newRoot->left = root;
    root->right = transferred;

    // Updates heights - goes root first, since it's now lower in the tree
    root->height = 1 + max_int(get_height(root->left), get_height(root->right));
    newRoot->height = 1 + max_int(get_height(newRoot->left), get_height(newRoot->right));

    return newRoot;
}

AVLNode* rotate_right(AVLNode *root) {
    if (root == NULL || root->left == NULL) {
        return root;
    }

    AVLNode *newRoot = root->left;
    AVLNode *transferred = newRoot->right;

    // Performs rotation
    newRoot->right = root;
    root->left = transferred;

    // Updates heights - goes root first, since it's now lower in the tree
    root->height = 1 + max_int(get_height(root->left), get_height(root->right));
    newRoot->height = 1 + max_int(get_height(newRoot->left), get_height(newRoot->right));

    return newRoot;
}

AVLNode* insert_song_avl(AVLNode *root, Song *song) {
    if (song == NULL) {
        return root;
    }

    if (root == NULL) {
        return create_avl_node(song);
    }

    int cmp = strcmp(song->title, root->song->title);
    if (cmp < 0) {
        root->left = insert_song_avl(root->left, song);
    } else if (cmp > 0) {
        root->right = insert_song_avl(root->right, song);
    } else {
        // Duplicates title but does not insert
        return root;
    }

    // Updates this node's height now that a node was added below it
    root->height = 1 + max_int(get_height(root->left), get_height(root->right));

    int balance = get_balance(root);

    // Left Left case
    if (balance > 1 && get_balance(root->left) >= 0) {
        return rotate_right(root);
    }
    // Left Right case
    if (balance > 1 && get_balance(root->left) < 0) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    // Right Right case
    if (balance < -1 && get_balance(root->right) <= 0) {
        return rotate_left(root);
    }
    // Right Left case
    if (balance < -1 && get_balance(root->right) > 0) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }

    return root;
}

Song* search_song_avl(AVLNode *root, char *title) {
    if (root == NULL || title == NULL) {
        return NULL;
    }

    int cmp = strcmp(title, root->song->title);
    if (cmp == 0) {
        return root->song;
    } else if (cmp < 0) {
        return search_song_avl(root->left, title);
    } else {
        return search_song_avl(root->right, title);
    }
}

void print_inorder_avl(AVLNode *root) {
    if (root == NULL) {
        return;
    }
    print_inorder_avl(root->left);
    print_song(root->song);
    print_inorder_avl(root->right);
}

void free_avl_tree(AVLNode *root) {
    if (root == NULL) {
        return;
    }

    free_avl_tree(root->left);
    free_avl_tree(root->right);
    free_song(root->song);
    free(root);
}
