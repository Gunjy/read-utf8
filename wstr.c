#include <stdlib.h>
#include <time.h>
#include "wstr.h"

static char *
get_wchar(FILE *f, uint32_t *wchr_val)
{
	int width = 1;
	
	char c = fgetc(f);
	
	if ((c & 0xF0) == 0xF0)
		width = 4;
	else if ((c & 0xE0) == 0xE0)
		width = 3;
	else if ((c & 0xC0) == 0xC0)
		width = 2;
	
	char *wchr = (char*)calloc((size_t)(width + 1), sizeof(char));
	if (wchr == NULL)
		return NULL;
	
	char *p = wchr;
	
	*p = c;
	while (--width)
	{
		*wchr_val |= (((uint32_t)(*p)) & 0xFF) << (width * 8);
		*++p = fgetc(f);
	}
	
	*wchr_val |= (((uint32_t)(*p)) & 0xFF) << (width * 8);
	
	*++p = '\0';
	
	return wchr;
}

static char *
trim_wstr(char *str, int cons_chrs)
{
	char *wstr = (char *)calloc((size_t)(cons_chrs + 1),  sizeof(char));
	if (wstr == NULL)
		return NULL;
	
	char *p = wstr;
	
	while (cons_chrs--)
		*p++ = *str++;
	
	*p = '\0';
	
	return wstr;
}

int
func_in(uint32_t **alph, uint32_t wchr_val)
{
	uint32_t *chr;
	while ((chr = *alph++) != NULL)
	{
		if (*chr == wchr_val)
			return 1;
	}
	
	return 0;
}

void *
read_wstr (void *args)
{
	int *res = (int *)malloc(sizeof(int));
	*res = 0;
	
	WSTRARGS *wstr_args = (WSTRARGS *)args;
	
	struct timespec thread_sleep = { 0, 1000000L }; // 1 мс
	
	char *wchr;
	uint32_t wchr_val;
	
	char *wstr = (char *)calloc((size_t)(MAXSTR_LEN * 4),  sizeof(char));
	if (wstr == NULL)
	{
		*res = -1;
		return (void *)res;
	}
	
	char *p = wstr;
	int cons_chrs = 0;
	
	while (1)
	{
		wchr_val = 0;
		if ((wchr = get_wchar(wstr_args -> f, &wchr_val)) == NULL)
		{
			*res = -1;
			return (void *)res;
		}
		
		if (func_in(wstr_args -> alph, wchr_val)) // если буква есть в нашем алфавите
		{
			while (*wchr != '\0') // добавляем букву в слово
			{
				*p++ = *wchr++;
				cons_chrs++;
			}
		}
		else if(cons_chrs)
		{
			if ((p = trim_wstr(wstr, cons_chrs)) == NULL)
			{
				*res = -1;
				return (void *)res;
			}
			
			pthread_mutex_lock(wstr_args -> fifo_m);
			int status = add_fifo(wstr_args -> st, p);
			pthread_mutex_unlock(wstr_args -> fifo_m);
			
			int timeout = TIMEOUT;
			while (status && --timeout)
			{
				nanosleep(&thread_sleep, NULL);
				pthread_mutex_lock(wstr_args -> fifo_m);
				status = add_fifo(wstr_args -> st, p);
				pthread_mutex_unlock(wstr_args -> fifo_m);
			}
			
			if (!timeout)
			{
				*res = -1;
				return (void *)res;
			}
			
			(wstr_args -> stat -> wstr_cnt)++;
			p = wstr;
			cons_chrs = 0;
		}
		
		if (*wchr == EOF)
			break;
		
		if ((*wchr != '\n') && (*wchr != '\r') && (*wchr != '\t')) 
			(wstr_args -> stat -> wchr_cnt)++;
	}
	
	// добавляем знак окончания записи в очередь
	pthread_mutex_lock(wstr_args -> fifo_m);
	int status = add_fifo(wstr_args -> st, "\r\t\n");
	pthread_mutex_unlock(wstr_args -> fifo_m);
			
	int timeout = TIMEOUT;
	while (status && --timeout)
	{
		nanosleep(&thread_sleep, NULL);
		pthread_mutex_lock(wstr_args -> fifo_m);
		status = add_fifo(wstr_args -> st, "\r\t\n");
		pthread_mutex_unlock(wstr_args -> fifo_m);
	}
	
	if (!timeout)
	{
		*res = -1;
		return (void *)res;
	}
	
	free (wstr);
	
	return (void *)res;
}