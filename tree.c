#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "index.h"
#include "pes.h"

int tree_from_index(Index *idx, unsigned char *out_hash)
{
    char buffer[8192] = {0};

    for (size_t i = 0; i < idx->count; i++)
    {
        char line[512];
        snprintf(line, sizeof(line), "%o blob %s %s\n",
                 idx->entries[i].mode,
                 idx->entries[i].hash_hex,
                 idx->entries[i].path);

        strcat(buffer, line);
    }

    return object_write("tree", buffer, strlen(buffer), out_hash);
}
