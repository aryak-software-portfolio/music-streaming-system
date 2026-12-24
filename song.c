#include <stdio.h> 
#include <stdlib.h> 
#include <string.h>

#include "song.h"

Song* create_song(char *title, char *artist, int duration) {
    Song *newSong = malloc(sizeof(Song)); 
    if (newSong == NULL) 
        return NULL; 

    newSong->title = malloc(sizeof(char) * (strlen(title)+1)); 
    if (newSong->title == NULL) {
        free(newSong); 
        return NULL; 
    }
    strcpy(newSong->title, title); 

    newSong->artist = malloc(sizeof(char) * (strlen(artist)+1)); 
    if (newSong->artist == NULL) {
        free(newSong->title); 
        free(newSong); 
        return NULL; 
    }
    strcpy(newSong->artist, artist);
    
    newSong->duration = duration; 
    newSong->popularity = 0; // A new song's popularity is initialized to 0
    newSong->heapIndex = -1; // A new song's not in the heap, hence, index -1
    return newSong; 
}

Song* copy_song(Song *song) {
    if (song == NULL) return NULL; 

    Song *newCopy = create_song(song->title, song->artist, song->duration); 
    if (newCopy == NULL) {
        printf("Could not copy song.\n"); 
        return NULL; 
    }
    newCopy->popularity = song->popularity; 
    newCopy->heapIndex = song->heapIndex; 
    return newCopy;     
}

void print_song(Song *song) {
    if (song) {
        int minutes = song->duration / 60; 
        int seconds = song->duration % 60; 
        printf("%s - %s (%d:%02d)\n", song->title, song->artist, minutes, seconds);
    }
} 


void free_song(Song *song) {
    if (song != NULL) {
        free(song->title); 
        free(song->artist); 
        free(song); 
    }
}
