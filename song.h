#ifndef SONG_H
#define SONG_H

typedef struct song {
    char *title;    // Song's title string
    char *artist;   // Artist name
    int duration;   // Duration of the song in seconds
    int popularity; // A popularity score
    int heapIndex;  // Will keep the index when in heap
} Song;

Song* create_song(char *title, char *artist, int duration); 
Song* copy_song(Song *song);
void print_song(Song *song); 
void free_song(Song *song);

#endif