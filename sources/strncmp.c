/*
 * strncmp.c
 *
 *  Created on: 29.05.2013
 *      Author: mfro
 */

#include <string.h>
#include <sys/types.h>

#if defined(__GNUC__) && __GNUC__ >= 7
#pragma GCC diagnostic ignored "-Wnonnull-compare"
#endif

int strncmp(const char *scan1, const char *scan2, size_t n)
{
	unsigned char c1, c2;

	if (!scan1) {
		return scan2 ? -1 : 0;
	}
	if (!scan2) return 1;

	/* compare at most n characters, never read beyond them */
	while (n-- > 0) {
		c1 = (unsigned char) *scan1++;
		c2 = (unsigned char) *scan2++;

		if (c1 != c2)
			return c1 - c2;	/* unsigned: NUL collates lowest */
		if (c1 == '\0')
			break;
	}

	return 0;
}
