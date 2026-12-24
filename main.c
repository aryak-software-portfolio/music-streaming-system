#include <stdio.h> 
#include <string.h>
#include <stdlib.h>

#include "bst.h" 
#include "avl.h" 
#include "heap.h" 

#define MAX_LINE_LENGTH 200

// Reads the file to import song data to the given BST.
// Returns 1 if successful, 0 otherwise.
int importFileToBST(char *filename, BSTNode **root) {
    FILE *fptr = fopen(filename, "r"); 
    if (fptr == NULL) {
        printf("Could not open file.\n"); 
        return 0; 
    } 
    char line[MAX_LINE_LENGTH]; 
    char *title, *artist, *duration; 
    Song *songToAdd; 

    while (fgets(line, MAX_LINE_LENGTH-1, fptr)) {
        title = strtok(line, ","); 
        artist = strtok(NULL, ","); 
        duration = strtok(NULL, ","); 

        songToAdd = create_song(title, artist, atoi(duration)); 
        *root = insert_song((*root), songToAdd);
	free_song(songToAdd); 
    }
    fclose(fptr); 
    return 1; 
}

AVLNode* transferBST2AVL(BSTNode *bstRoot, AVLNode *avlRoot) {
    
    if (bstRoot == NULL) return avlRoot; 
    //printf("   DEBUG: in transferBST2AVL at the node for %s\n", bstRoot->song->title);

    avlRoot = insert_song_avl(avlRoot, bstRoot->song);
    //print_inorder_avl(avlRoot);
    avlRoot = transferBST2AVL(bstRoot->left, avlRoot);
    avlRoot = transferBST2AVL(bstRoot->right, avlRoot);
    return  avlRoot; 
}

void playedNTimes(char *title, int n, AVLNode *catalog, MaxHeap *heap) {
    Song *searchRes = search_song_avl(catalog, title); 
    if (searchRes == NULL) 
        return; 

    if (searchRes->popularity == 0 && n > 0) {
        searchRes->popularity += n; 
        insert_song_heap(heap, searchRes);
    } else if (searchRes->popularity > 0) {    
        increasePopularityBy(heap, searchRes->heapIndex, n); 
    }
}

int main() {
    BSTNode *testBST = NULL; 

    char filename[] = "songs.txt"; 

    // read the file to populate the tree
    int isImported = importFileToBST(filename, &testBST); 
    if (!isImported) {
        printf("Could not import data.\n"); 
        free_tree(testBST); 
        return 1; 
    }

    printf("The BST height is: %d\n", height(testBST)); 
    print_inorder(testBST); 
    printf("\n"); 
    char searchName[] = "Ain't No Sunshine"; // test with different names
    Song* searchResult = search_song(testBST, searchName); 
    if (searchResult) {
        printf("Song \"%s\" is in the catalog as: ", searchName); 
        print_song(searchResult); 
    } else {
        printf("Song \"%s\" is not in the catalog.\n", searchName); 
    }

    AVLNode *testAVL = NULL; 
    testAVL = transferBST2AVL(testBST, testAVL); 
    free_tree(testBST); 

    printf("\nThe AVL height is: %d\n", get_height(testAVL)); 
    print_inorder_avl(testAVL); 
    printf("\n");

    MaxHeap *popularityHeap = create_heap(30); 
    print_heap(popularityHeap); 

    playedNTimes("Levitating", 2, testAVL, popularityHeap); 
    playedNTimes("Wonderwall", 5, testAVL, popularityHeap); 

    print_heap(popularityHeap); 

    playedNTimes("Respect", 3, testAVL, popularityHeap); 
    playedNTimes("Levitating", 4, testAVL, popularityHeap); 

    print_heap(popularityHeap); 
    free_heap(popularityHeap); 
    free_avl_tree(testAVL);

    return 0; 
}
