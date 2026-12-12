#ifndef __WSTR_H__
#define __WSTR_H__

#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include "main.h"
#include "fifo.h"

#define MAXSTR_LEN 200

typedef struct wstr_args
{
	FILE *f;
	FIFO *st;
	uint32_t **alph;
	STAT *stat;
	pthread_mutex_t *fifo_m;
} WSTRARGS;

void * read_wstr (void *args);

#endif