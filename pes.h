#ifndef PES_H
#define PES_H

#include <stddef.h>

#define HASH_SIZE 32

const char *pes_author();

int object_write(const char *type, const void *data, size_t size, unsigned char *out_hash);
int object_read(const unsigned char *hash, char *type, void **data, size_t *size);

#endif
