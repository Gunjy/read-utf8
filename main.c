#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include "main.h"
#include "alph.h"
#include "wstr.h"
#include "fifo.h"
#include "btree.h"

int
main(int argc, char **argv)
{
	FILE *f;
	FIFO st;
	uint32_t **alph;
	BTREE *wstrs = NULL;
	STAT stat = { 0, 0, 0 };
	
	pthread_mutex_t fifo_m;
	
	pthread_t wstr_trd;
	void *wstr_res;
	
	pthread_t btree_trd;
	void *btree_res;
	
	if (argc < 2)
	{
		printf("Не указано имя файла\n");
		return -1;
	}
	
	if ((f = fopen(ALPH_PATH, "r")) == NULL)
	{
		printf("Отсутствует файл \"%s\"\n", ALPH_PATH);
		return -1;
	}
	
	if ((alph = read_alph(f)) == NULL)
	{
		printf("Ошибка чтения \"%s\"\n", ALPH_PATH);
		fclose(f);
		return -1;
	}
	
	fclose(f);
	
	if ((f = fopen(*++argv, "r")) == NULL)
	{
		printf("Не удалось открыть файл \"%s\"\n", *argv);
		return -1;
	}
	
	if (init_fifo(&st))
	{
		printf("init_fifo error\n");
		fclose(f);
		return -1;
	}
	
	if (pthread_mutex_init(&fifo_m, NULL))
	{
		printf("pthread_mutex_init error\n");
		fclose(f);
		return -1;
	}
	
	WSTRARGS wstr_args = { f, &st, alph, &stat, &fifo_m };
	BTREEARGS btree_args = { wstrs, &st, alph, &stat, &fifo_m };
	
	if (pthread_create(&wstr_trd, NULL, read_wstr, (void *)&wstr_args))
	{
		printf("pthread_create error\n");
		fclose(f);
		return -1;
	}
	
	if (pthread_create(&btree_trd, NULL, add_wstr, (void *)&btree_args))
	{
		printf("pthread_create error\n");
		fclose(f);
		return -1;
	}
	
	if (pthread_join(wstr_trd, &wstr_res))
	{
		printf("pthread_join error\n");
		fclose(f);
		return -1;
	}
	
	if (pthread_join(btree_trd, &btree_res))
	{
		printf("pthread_join error\n");
		fclose(f);
		return -1;
	}
	
	if (*(int *)wstr_res)
	{
		printf("Ошибка чтения файла \"%s\"\n", *argv);
		fclose(f);
		return -1;
	}
	
	wstrs = (BTREE *)btree_res;
	
	if (wstrs == NULL)
	{
		printf("Ошибка чтения файла \"%s\"\n", *argv);
		fclose(f);
		return -1;
	}
	
	free(st.storage);
	pthread_mutex_destroy(&fifo_m);
	fclose(f);
	
	printf("Количество символов в тексте        - %d\n", stat.wchr_cnt);
	printf("Количество слов в тексте            - %d\n", stat.wstr_cnt);
	printf("Количество уникальных слов в тексте - %d\n", stat.unq_cnt);
	
	return 0;
}