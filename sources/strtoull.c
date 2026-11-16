#include <limits.h>
#include <stdlib.h>
#include "lib.h"

# ifndef LLONG_MAX
#  define LLONG_MAX	__LONG_LONG_MAX__
# endif
# ifndef ULLONG_MAX
#  define ULLONG_MAX	(LLONG_MAX * 2ULL + 1)
# endif

unsigned long long strtoull(const char *nptr, char **endptr, int base) {
	int sign;
	unsigned long long ret = __strtoull_internal(nptr, endptr, base, &sign);

	if (sign & STRTOUL_OVERFLOW)
		return ULLONG_MAX; /* even with a minus sign */

	return (sign & STRTOUL_NEGATIVE) ? -ret : ret;
}
