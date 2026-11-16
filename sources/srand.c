#include <stdlib.h>
#include <limits.h>

extern long _lseed;	/* defined in rand.c */

#define  M   2147483647L    /*  Modulus of rand(): 2^31 - 1 */

void srand(unsigned int seed)
{
	/*
	 * the generator in rand() only works with seeds from 1 to M - 1,
	 * with 0 it would return 0 forever
	 */
	_lseed = (long)(seed % (unsigned long)M);

	if (_lseed == 0)
		_lseed = 1;
}
