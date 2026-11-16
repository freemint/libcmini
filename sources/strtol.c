#include <limits.h>
#include <stdlib.h>
#include <errno.h>
#include "lib.h"

long strtol(const char *nptr, char **endptr, int base) {
	int sign;
	unsigned long ret = __strtoul_internal(nptr, endptr, base, &sign);

	if (sign & STRTOUL_NEGATIVE) {
		if (ret > (unsigned long)LONG_MAX + 1) {
			__set_errno(ERANGE);
			return LONG_MIN;
		}
		return -ret;
	}

	if (ret > LONG_MAX) {
		__set_errno(ERANGE);
		return LONG_MAX;
	}
	return ret;
}
