#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <openssl/sha.h>
#include "pes.h"

static void hash_to_hex(unsigned char *hash, char *hex)
{
    for (int i = 0; i < 32; i++)
        sprintf(hex + i * 2, "%02x", hash[i]);
}

int object_write(const char *type, const void *data, size_t size, unsigned char *out_hash)
{
    char header[64];
    int header_len = snprintf(header, sizeof(header), "%s %zu", type, size) + 1;

    size_t total = header_len + size;
    char *buffer = malloc(total);

    memcpy(buffer, header, header_len);
    memcpy(buffer + header_len, data, size);

    SHA256((unsigned char *)buffer, total, out_hash);

    char hex[65];
    hash_to_hex(out_hash, hex);

    mkdir(".pes/objects", 0755);

    char dir[256];
    snprintf(dir, sizeof(dir), ".pes/objects/%.2s", hex);
    mkdir(dir, 0755);

    char path[512];
    snprintf(path, sizeof(path), "%s/%s", dir, hex + 2);

    FILE *f = fopen(path, "wb");
    fwrite(buffer, 1, total, f);
    fclose(f);

    free(buffer);
    return 0;
}

int object_read(const unsigned char *hash, char *type, void **data, size_t *size)
{
    char hex[65];
    hash_to_hex((unsigned char *)hash, hex);

    char path[512];
    snprintf(path, sizeof(path), ".pes/objects/%.2s/%s", hex, hex + 2);

    FILE *f = fopen(path, "rb");
    if (!f) return -1;

    fseek(f, 0, SEEK_END);
    size_t len = ftell(f);
    rewind(f);

    char *buffer = malloc(len);
    fread(buffer, 1, len, f);
    fclose(f);

    sscanf(buffer, "%s %zu", type, size);

    char *content = strchr(buffer, '\0') + 1;

    *data = malloc(*size);
    memcpy(*data, content, *size);

    free(buffer);
    return 0;
}
