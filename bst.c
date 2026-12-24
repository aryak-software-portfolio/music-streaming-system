/*
COP3502 CS1 - Summer 2026
Programming Assignment 3: New Features to the Music App
File 1: bst.c
Arya Kamat
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bst.h"

// Helper function that allocates a new BSTNode that holds a deep copy of the given song
// Returns NULL if song is NULL or if allocation/copy fails
static BSTNode* create_bst_node(Song *song) {
    if (song == NULL) {
        return NULL;
    }

    BSTNode *newNode = malloc(sizeof(BSTNode));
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
    return newNode;
}

BSTNode* insert_song(BSTNode *root, Song *song) {
    // Nothing to insert if the song itself doesn't exist
    if (song == NULL) {
        return root;
    }

    if (root == NULL) {
        return create_bst_node(song);
    }

    int cmp = strcmp(song->title, root->song->title);
    if (cmp < 0) {
        root->left = insert_song(root->left, song);
    } else if (cmp > 0) {
        root->right = insert_song(root->right, song);
    }
    // cmp == 0 means it's a duplicate song so it's not inserted

    return root;
}

Song* search_song(BSTNode *root, char *title) {
    if (root == NULL || title == NULL) {
        return NULL;
    }

    int cmp = strcmp(title, root->song->title);
    if (cmp == 0) {
        return root->song;
    } else if (cmp < 0) {
        return search_song(root->left, title);
    } else {
        return search_song(root->right, title);
    }
}

void print_inorder(BSTNode *root) {
    if (root == NULL) {
        return;
    }
    print_inorder(root->left);
    print_song(root->song);
    print_inorder(root->right);
}

int height(BSTNode *root) {
    if (root == NULL) {
        return -1;
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

void free_tree(BSTNode *root) {
    if (root == NULL) {
        return;
    }

    free_tree(root->left);
    free_tree(root->right);
    free_song(root->song);
    free(root);
}
