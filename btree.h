#ifndef __BTREE_H__
#define __BTREE_H__

#include <stdint.h>
#include <pthread.h>
#include "main.h"
#include "fifo.h"

typedef struct wstr_node
{
	int count;
	char *wstr;
	struct wstr_node *low;
	struct wstr_node *high;
} BTREE;

typedef struct btree_args
{
	BTREE *wstrs;
	FIFO *st;
	uint32_t **alph;
	STAT *stat;
	pthread_mutex_t *fifo_m;
} BTREEARGS;

void * add_wstr(void *args);

#endif