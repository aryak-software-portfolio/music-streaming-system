# Music Streaming System

The song search and trending features of a music app, built on data structures I wrote in C. Solo project, May 2026 – Jul 2026, made as coursework at UCF.

## Run it

```
gcc *.c -o music
./music
```

The program loads the songs in `songs.txt`, searches for one, then ranks songs as they're played.

## What I wrote

| File | What it shows |
|---|---|
| [avl.c](avl.c) | Self-balancing AVL tree that keeps songs sorted by title. Search stays fast even when songs are added in alphabetical order. |
| [bst.c](bst.c) | Basic binary search tree with the same features, for comparison. |
| [heap.c](heap.c) | Max-heap that keeps the most popular song on top. Each song stores its position in the heap, so its popularity can be raised without searching for it. |

## Provided by the course

`main.c`, `song.c`, `songs.txt` and the header files.
