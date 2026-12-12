#include <stdlib.h>
#include "fifo.h"

int
init_fifo(FIFO *st)
{	
	st -> storage = (char **)calloc((size_t)CHUNK, sizeof(char *));
	if (st -> storage == NULL)
		return -1;
	
	st -> read_p = st -> storage;
	st -> write_p = st -> storage;
	
	return 0;
}

int
add_fifo(FIFO *st, char *wstr)
{
	if ((st -> write_p - CHUNK) == st -> storage) // если достигнут конец массива для хранения
	{
		if (st -> read_p == st -> write_p) // переходим в начало
		{
			st -> read_p = st -> storage;
			st -> write_p = st ->storage;
		}
		else
			return 1;
	}
	
	*(st -> write_p) = wstr;
	*++(st -> write_p);
	
	return 0;
}

char *
read_fifo(FIFO *st)
{	
	if (st -> read_p == st -> write_p)
		return NULL;
	
	return *(st -> read_p)++;
}


