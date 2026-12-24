#ifndef HEAP_H
#define HEAP_H

#include "song.h"

typedef struct max_heap {
    Song **songs;
    int count;
    int capacity;
} MaxHeap;

MaxHeap* create_heap(int capacity);  
void insert_song_heap(MaxHeap *heap, Song *song); 
void increasePopularityBy(MaxHeap *heap, int index, int increment); 
Song* peek_top_song(MaxHeap *heap); 
Song* extract_top_song(MaxHeap *heap); 
void print_heap(MaxHeap *heap);  
void free_heap(MaxHeap *heap);

#endif