#include <limits.h>
#include <stdlib.h>
#include "lib.h"

unsigned long strtoul(const char *nptr, char **endptr, int base) {
	int sign;
	unsigned long ret = __strtoul_internal(nptr, endptr, base, &sign);

	if (sign & STRTOUL_OVERFLOW)
		return ULONG_MAX; /* even with a minus sign */

	return (sign & STRTOUL_NEGATIVE) ? -ret : ret;
}
