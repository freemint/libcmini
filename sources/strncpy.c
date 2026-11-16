/*
 * strncpy.c
 *
 *  Created on: 29.05.2013
 *      Author: mfro
 */

#include <string.h>

char *strncpy(char *dst, const char *src, size_t max)
{
	char *dscan = dst;

	/* size_t counter: max may be larger than LONG_MAX, e.g. SIZE_MAX */
	while (max > 0) {
		--max;
		if ((*dscan++ = *src++) == '\0')
			break;
	}
	while (max > 0) {
		--max;
		*dscan++ = '\0';
	}
	return dst;
}
