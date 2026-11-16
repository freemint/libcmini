#include <limits.h>
#include <stdlib.h>
#include <errno.h>
#include "lib.h"

# ifndef LLONG_MIN
#  define LLONG_MIN	(-LLONG_MAX-1)
# endif
# ifndef LLONG_MAX
#  define LLONG_MAX	__LONG_LONG_MAX__
# endif
# ifndef ULLONG_MAX
#  define ULLONG_MAX	(LLONG_MAX * 2ULL + 1)
# endif

long long strtoll(const char *nptr, char **endptr, int base) {
	int sign;
	unsigned long long ret = __strtoull_internal(nptr, endptr, base, &sign);

	if (sign & STRTOUL_NEGATIVE) {
		if (ret > (unsigned long long)LLONG_MAX + 1) {
			__set_errno(ERANGE);
			return LLONG_MIN;
		}
		return -ret;
	}

	if (ret > LLONG_MAX) {
		__set_errno(ERANGE);
		return LLONG_MAX;
	}
	return ret;
}
