#ifndef INDEX_H
#define INDEX_H

#include <stddef.h>
#include <time.h>

#define MAX_ENTRIES 1000

typedef struct {
    int mode;
    char hash_hex[65];
    long mtime;
    long size;
    char path[256];
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_ENTRIES];
    size_t count;
} Index;

int index_load(Index *idx);
int index_save(Index *idx);
int index_add(Index *idx, const char *path);

#endif
