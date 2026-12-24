/*
COP3502 CS1 - Summer 2026
Programming Assignment 3: New Features to the Music App
File 3: heap.c
Arya Kamat
*/

#include <stdio.h>
#include <stdlib.h>

#include "heap.h"

// Helper function that swaps two songs stored in the heap array (by index) and keeps each song's heapIndex field in sync with its new position
static void swap_songs(MaxHeap *heap, int i, int j) {
    Song *temp = heap->songs[i];
    heap->songs[i] = heap->songs[j];
    heap->songs[j] = temp;

    heap->songs[i]->heapIndex = i;
    heap->songs[j]->heapIndex = j;
}

// Helper function that moves the song at index i up toward the root until the max-heap property is restored
static void sift_up(MaxHeap *heap, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap->songs[parent]->popularity < heap->songs[i]->popularity) {
            swap_songs(heap, parent, i);
            i = parent;
        } else {
            break;
        }
    }
}

// Helper function that moves the song at index i down toward the leaves until the max-heap property is restored
static void sift_down(MaxHeap *heap, int i) {
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < heap->count &&
            heap->songs[left]->popularity > heap->songs[largest]->popularity) {
            largest = left;
        }
        if (right < heap->count &&
            heap->songs[right]->popularity > heap->songs[largest]->popularity) {
            largest = right;
        }

        if (largest == i) {
            break;
        }

        swap_songs(heap, i, largest);
        i = largest;
    }
}

MaxHeap* create_heap(int capacity) {
    if (capacity <= 0) {
        return NULL;
    }

    MaxHeap *heap = malloc(sizeof(MaxHeap));
    if (heap == NULL) {
        return NULL;
    }

    heap->songs = malloc(sizeof(Song*) * capacity);
    if (heap->songs == NULL) {
        free(heap);
        return NULL;
    }

    heap->count = 0;
    heap->capacity = capacity;
    return heap;
}

void insert_song_heap(MaxHeap *heap, Song *song) {
    if (heap == NULL || song == NULL) {
        return;
    }

    if (heap->count >= heap->capacity) {
        printf("Heap is full. Cannot insert song.\n");
        return;
    }

    int i = heap->count;
    heap->songs[i] = song;
    song->heapIndex = i;
    heap->count++;

    sift_up(heap, i);
}

void increasePopularityBy(MaxHeap *heap, int index, int increment) {
    if (heap == NULL || index < 0 || index >= heap->count) {
        return;
    }

    heap->songs[index]->popularity += increment;

    sift_up(heap, index);
}

Song* peek_top_song(MaxHeap *heap) {
    if (heap == NULL || heap->count == 0) {
        return NULL;
    }
    return heap->songs[0];
}

Song* extract_top_song(MaxHeap *heap) {
    if (heap == NULL || heap->count == 0) {
        return NULL;
    }

    Song *top = heap->songs[0];
    top->heapIndex = -1; // No longer in the heap

    heap->count--;
    if (heap->count > 0) {
        heap->songs[0] = heap->songs[heap->count];
        heap->songs[0]->heapIndex = 0;
        sift_down(heap, 0);
    }

    return top;
}

void print_heap(MaxHeap *heap) {
    printf("Max heap:\n");
    if (heap == NULL) {
        return;
    }
    for (int i = 0; i < heap->count; i++) {
        printf(" ");
        print_song(heap->songs[i]);
    }
}

void free_heap(MaxHeap *heap) {
    if (heap == NULL) {
        return;
    }
    // Only need to free our own structures
    free(heap->songs);
    free(heap);
}
