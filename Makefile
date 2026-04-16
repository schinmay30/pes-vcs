CC=gcc
CFLAGS=-Wall -lssl -lcrypto

all: pes

pes: pes.c object.c tree.c index.c commit.c
	$(CC) pes.c object.c tree.c index.c commit.c -o pes $(CFLAGS)

clean:
	rm -f pes
