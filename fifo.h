#ifndef __FIFO_H__
#define __FIFO_H__

#define CHUNK 10000
#define TIMEOUT 1000

typedef struct fifo
{
	char **read_p;
	char **write_p;
	char **storage;
} FIFO;

int init_fifo(FIFO *);
int add_fifo(FIFO *, char *);

char * read_fifo(FIFO *);

#endif