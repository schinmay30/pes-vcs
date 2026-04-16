#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "index.h"
#include "pes.h"

int index_load(Index *idx)
{
    FILE *f = fopen(".pes/index", "r");
    if (!f)
    {
        idx->count = 0;
        return 0;
    }

    idx->count = 0;

    while (!feof(f))
    {
        IndexEntry e;
        if (fscanf(f, "%o %64s %ld %ld %s\n",
                   &e.mode, e.hash_hex, &e.mtime, &e.size, e.path) == 5)
        {
            idx->entries[idx->count++] = e;
        }
    }

    fclose(f);
    return 0;
}

int index_save(Index *idx)
{
    FILE *f = fopen(".pes/index", "w");
    if (!f) return -1;

    for (size_t i = 0; i < idx->count; i++)
    {
        IndexEntry *e = &idx->entries[i];
        fprintf(f, "%o %s %ld %ld %s\n",
                e->mode, e->hash_hex, e->mtime, e->size, e->path);
    }

    fclose(f);
    return 0;
}

int index_add(Index *idx, const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return -1;

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    rewind(f);

    char *data = malloc(size);
    fread(data, 1, size, f);
    fclose(f);

    unsigned char hash[32];
    object_write("blob", data, size, hash);

    char hex[65];
    for (int i = 0; i < 32; i++)
        sprintf(hex + i * 2, "%02x", hash[i]);

    IndexEntry e;
    e.mode = 100644;
    strcpy(e.hash_hex, hex);
    strcpy(e.path, path);
    e.size = size;
    e.mtime = time(NULL);

    idx->entries[idx->count++] = e;

    free(data);

    // ✅ PRINT
    printf("Added: %s\n", path);

    return 0;
}
