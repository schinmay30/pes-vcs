#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "commit.h"
#include "tree.h"
#include "index.h"
#include "pes.h"

int commit_create(const char *message)
{
    Index idx;
    index_load(&idx);

    unsigned char tree_hash[32];
    tree_from_index(&idx, tree_hash);

    char tree_hex[65];
    for (int i = 0; i < 32; i++)
        sprintf(tree_hex + i * 2, "%02x", tree_hash[i]);

    char parent_hex[65] = {0};
    FILE *pf = fopen(".pes/refs/heads/main", "r");
    if (pf)
    {
        fscanf(pf, "%64s", parent_hex);
        fclose(pf);
    }

    time_t now = time(NULL);

    char commit[4096];

    if (strlen(parent_hex) > 0)
    {
        snprintf(commit, sizeof(commit),
                 "tree %s\nparent %s\nauthor %s %ld\ncommitter %s %ld\n\n%s\n",
                 tree_hex, parent_hex,
                 pes_author(), now,
                 pes_author(), now,
                 message);
    }
    else
    {
        snprintf(commit, sizeof(commit),
                 "tree %s\nauthor %s %ld\ncommitter %s %ld\n\n%s\n",
                 tree_hex,
                 pes_author(), now,
                 pes_author(), now,
                 message);
    }

    unsigned char commit_hash[32];
    object_write("commit", commit, strlen(commit), commit_hash);

    char hex[65];
    for (int i = 0; i < 32; i++)
        sprintf(hex + i * 2, "%02x", commit_hash[i]);

    FILE *f = fopen(".pes/refs/heads/main", "w");
    fprintf(f, "%s\n", hex);
    fclose(f);

    // ✅ PRINT
    printf("Committed successfully\n");

    return 0;
}
