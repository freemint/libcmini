#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

char *itoa(int value, char *buffer, int radix);

extern char const __itoa_numstr[16];

char *itoa(int value, char *buffer, int radix)
{
	char *p;
	int neg = 0;
	unsigned long uvalue;
	char tmpbuf[8 * sizeof(long) + 2];
	short i = 0;

	if (radix < 2 || radix > 16)
	{
		/* __itoa_numstr only has 16 digits */
		*buffer = '\0';
		return buffer;
	}

	if (value < 0)
	{
		neg = 1;
		/* unsigned negation also works for INT_MIN/LONG_MIN */
		uvalue = -(unsigned long)value;
	} else
	{
		uvalue = value;
	}
	do {
		tmpbuf[i++] = __itoa_numstr[uvalue % radix];
	} while ((uvalue /= radix) != 0);

	if (neg)
		tmpbuf[i++] = '-';
	p = buffer;
	while (--i >= 0)	/* reverse it back  */
		*p++ = tmpbuf[i];
	*p = '\0';

	return buffer;
}

#if !(defined(__MSHORT__) || defined(__PUREC__) || defined(__AHCC__))
#if __GNUC__ >= 8
/* int and long have the same size here, but are different types */
#pragma GCC diagnostic ignored "-Wattribute-alias"
#endif
char *ltoa(long value, char *buffer, int radix) __attribute__((alias("itoa")));
#endif
