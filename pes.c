#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "index.h"
#include "commit.h"

const char *pes_author()
{
    char *env = getenv("PES_AUTHOR");
    return env ? env : "PES User <pes@localhost>";
}

void init_repo()
{
    mkdir(".pes", 0755);
    mkdir(".pes/objects", 0755);
    mkdir(".pes/refs", 0755);
    mkdir(".pes/refs/heads", 0755);

    FILE *f = fopen(".pes/HEAD", "w");
    fprintf(f, "ref: refs/heads/main\n");
    fclose(f);

    printf("Initialized empty PES repository\n");
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: pes <command>\n");
        return 1;
    }

    if (strcmp(argv[1], "init") == 0)
    {
        init_repo();
    }
    else if (strcmp(argv[1], "add") == 0)
    {
        Index idx;
        index_load(&idx);

        for (int i = 2; i < argc; i++)
        {
            index_add(&idx, argv[i]);
        }

        index_save(&idx);
    }
    else if (strcmp(argv[1], "commit") == 0)
    {
        if (argc < 4)
        {
            printf("Usage: pes commit -m \"message\"\n");
            return 1;
        }

        commit_create(argv[3]);
    }
    else if (strcmp(argv[1], "status") == 0)
    {
        FILE *f = fopen(".pes/index", "r");
        if (!f)
        {
            printf("No index\n");
            return 0;
        }

        char line[512];
        printf("Staged files:\n");

        while (fgets(line, sizeof(line), f))
        {
            printf("  %s", line);
        }

        fclose(f);
    }
    else if (strcmp(argv[1], "log") == 0)
    {
        FILE *f = fopen(".pes/refs/heads/main", "r");
        if (!f)
        {
            printf("No commits\n");
            return 0;
        }

        char hash[65];
        fscanf(f, "%s", hash);
        fclose(f);

        printf("Latest commit: %s\n", hash);
    }

    return 0;
}
