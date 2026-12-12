#include <stdlib.h>
#include "alph.h"

uint32_t **
read_alph(FILE *f)
{
	size_t len = 0;
	char c;
	uint32_t **alph;
	
	// запоминаем начало файла
	long pos = ftell(f);
	if (pos == -1L)
		return NULL;
	
	// считаем количество "букв в алфавите"
	while ((c = fgetc(f)) != EOF)
		if (c == ':')
			len++;
	
	if ((alph = (uint32_t **)calloc(++len, sizeof(uint32_t *))) == NULL)
		return NULL;
	
	// возвращаемся в начало файла
	if (fseek(f, pos, SEEK_SET))
		return NULL;
	
	uint32_t **pa = alph;
	while ((c = fgetc(f)) != EOF)
	{
		if (c == '[')
		{
			if ((c = fgetc(f)) == EOF)
				return NULL;
			
			uint32_t *chr = (uint32_t *)calloc(2, sizeof(uint32_t));
			if (chr == NULL)
				return NULL;
			
			uint32_t *pc = chr;
			while ((c >= '0') && (c <= '9'))
			{
				*pc = *pc * 10 + (c - '0');
				if ((c = fgetc(f)) == EOF)
					return NULL;
			}
			
			if ((c = fgetc(f)) == EOF)
				return NULL;
			if ((c = fgetc(f)) == EOF)
				return NULL;
			
			pc++;
			while ((c >= '0') && (c <= '9'))
			{
				*pc = *pc * 10 + (c - '0');
				if ((c = fgetc(f)) == EOF)
					return NULL;
			}
			
			*pa++ = chr;
		}
	}
	
	*pa = NULL;
	
	return alph;
}