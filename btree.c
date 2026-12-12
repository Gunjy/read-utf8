#include <stdlib.h>
#include <time.h>
#include "btree.h"

static uint32_t
get_ord(uint32_t **alph, char *wchr, int *wdt)
{
	int width = 1;
	uint32_t wchr_val = 0;
	
	if ((*wchr & 0xF0) == 0xF0)
		width = 4;
	else if ((*wchr & 0xE0) == 0xE0)
		width = 3;
	else if ((*wchr & 0xC0) == 0xC0)
		width = 2;
	
	*wdt = width;
	
	while (width--)
		wchr_val |= (((uint32_t)(*wchr++)) & 0xFF) << (width * 8);
	
	uint32_t *chr;
	while ((chr = *alph++) != NULL)
	{
		if (*chr++ == wchr_val)
			return *chr;
	}
		
	return -1;
}

static int
wstr_cmp(uint32_t **alph, char *lstr, char *rstr)
{
	int width;
	int cmp = 0;
	
	while (!cmp)
	{
		if ((*lstr == '\0') && (*rstr == '\0'))
			return cmp;
		else if (*lstr == '\0') // если первая строка короче
			return -1;
		else if (*rstr == '\0') // если вторая строка короче
			return 1;
		
		cmp += get_ord(alph, lstr, &width);
		lstr += width;
		
		cmp -= get_ord(alph, rstr, &width);
		rstr += width;
	}
	
	return cmp;
}

static BTREE *
add_node(BTREE *p, STAT *stat, uint32_t **alph, char *wstr)
{
	int cmp;
	
	if (p == NULL)
	{
		if ((p = (BTREE *)malloc(sizeof(BTREE))) == NULL)
			return NULL;
		
		p -> count = 1;
		p -> wstr = wstr;
		p -> low = p -> high = NULL;
		
		(stat -> unq_cnt)++;
	}
	else if ((cmp = wstr_cmp(alph, wstr, p -> wstr)) == 0)
		(p -> count)++;
	else if (cmp < 0)
		p -> low = add_node(p -> low, stat, alph, wstr);
	else
		p -> high = add_node(p -> high, stat, alph, wstr);
	
	return p;
}

void *
add_wstr(void *args)
{
	BTREEARGS *btree_args = (BTREEARGS *)args;
	
	struct timespec thread_sleep = { 0, 1000000L }; // 1 мс
	
	char *wstr;
	while (1)
	{
		pthread_mutex_lock(btree_args -> fifo_m);
		wstr = read_fifo(btree_args -> st);
		pthread_mutex_unlock(btree_args -> fifo_m);
		
		int timeout = TIMEOUT;
		while ((wstr == NULL) && --timeout)
		{
			nanosleep(&thread_sleep, NULL);
			pthread_mutex_lock(btree_args -> fifo_m);
			wstr = read_fifo(btree_args -> st);
			pthread_mutex_unlock(btree_args -> fifo_m);
		}
	
		if (!timeout)
			return NULL;
		
		char *p = wstr;
		if (*p++ == '\r')
			if (*p++ == '\t')
				if (*p++ == '\n')
					break;
		
		btree_args -> wstrs = add_node(btree_args -> wstrs, btree_args -> stat, btree_args -> alph, wstr);
				
		#ifdef DEBUG
		#include <stdio.h>
		printf("%s\n", wstr);
		#endif
	}
	
	return (void *)(btree_args -> wstrs);
}