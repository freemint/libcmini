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


#define ISSPACE(c) (((c) == ' ') || ((c) == '\t') || ((c) == '\n') || ((c) == '\r') || ((c) == '\v') || ((c) == '\f'))
#define ISDIGIT(c) ((c) >= '0' && (c) <= '9')
#define ISXDIGIT(c) (ISDIGIT(c) || (((c) & ~0x20) >= 'A' && ((c) & ~0x20) <= 'F'))

static inline
unsigned long long __mul64 (long long in, long mul, char *overflow) {
	unsigned long ret_lo;
	unsigned long ret_hi;

	unsigned long in_lo=in&0xffffffffUL, in_hi=in>>32;
	__asm__(
	"	clr.l		%0				\n" /* ret_lo = 0								*/
	"	clr.l		%1				\n" /* ret_hi = 0								*/
	"	bra		2f			\n"
	"1:							\n" /* }											*/
	"	lsr.l		#1, %5		\n" /* mul >>= 1								*/
	"	beq		3f			\n" /* if (mul == 0) goto end; 			*/

	"	add.l		%3, %3		\n" /* in <<= 1;								*/
	"	addx.l	%4, %4		\n"
	"	bcs		4f			\n" /* overflow?	goto overfl;			*/
	"2:							\n"
	"	btst.l	#0, %5		\n" /* if (mul & 0x01) {					*/
	"	beq		1b			\n"
	"	add.l		%3, %0		\n" /*   ret = ret + in;					*/
	"	addx.l	%4, %1		\n"
	"	bcc		1b			\n" /*   if(!overflow) goto loop;		*/
	"4:						\n"
	"	scs		%2				\n"
	"3:							\n"
	: "=d"(ret_lo), "=d"(ret_hi),"+d"(*overflow), "+d"(in_lo), "+d"(in_hi),"+d"(mul)
	);
	return (unsigned long long)ret_hi<<32 | ret_lo;
}

static inline
unsigned long long __add64 (long long in, long add, char *overflow) {

	unsigned long lo=in&0xffffffffUL, hi=in>>32;
	unsigned long zero=0;
	__asm__(
	"	add.l		%3, %0		\n"
	"	addx.l	%4, %1		\n"
	"	bcc		1f	\n"
	"	st			%2				\n"
	"1:				\n"
	: "+d"(lo), "+d"(hi),"+d"(*overflow)
	: "g"(add), "d"(zero)
	);
	return (unsigned long long)hi<<32 | lo;
}

unsigned long long __strtoull_internal(const char *nptr, char **endptr, int base, int *sign) {
	unsigned long long ret = 0;
	const char *ptr = nptr;
	int val;
	short ret_ok=0;
	char overflow=0;

	*sign = 0;

	if(base < 0 || base == 1 || base > 36) {
		__set_errno(EINVAL);
		goto error;
	}

	while(ISSPACE(*ptr)) ptr++; /* skip spaces */

	if(*ptr == '-') {
		*sign = STRTOUL_NEGATIVE;
		ptr++;
	} else if(*ptr == '+')
		ptr++;

	if(*ptr == '0') {
		/* a prefix is only skipped if a valid digit follows */
		int c = ptr[1] & ~0x20;

		if(c == 'X' && (base == 0 || base == 16) && ISXDIGIT(ptr[2])) {
			base = 16;
			ptr += 2;
		} else if(c == 'B' && (base == 0 || base == 2) && (ptr[2] == '0' || ptr[2] == '1')) {
			base = 2;
			ptr += 2;
		} else if(base == 0)
			base = 8;
	} else if(base == 0)
		base = 10;

	for( ;*ptr; ptr++) {
		if(ISDIGIT(*ptr))
			val = *ptr - '0';
		else {
			val = 10 + (*ptr&~0x20 /*TOUPPER*/) - 'A';
			if(val < 10) val = 37;
		}
		if(val >= base) break;
		ret_ok = 1;
		if(!overflow) {
			if(ret)
				ret = __mul64(ret, base, &overflow);
			ret = __add64(ret, val, &overflow);
		}
	}
	if(ret_ok) {
		if(endptr) *endptr = (char*)ptr;
		if(overflow) {
			*sign |= STRTOUL_OVERFLOW;
			__set_errno(ERANGE);
			return ULLONG_MAX;
		}
		return ret;
	}
error:
	/* no conversion performed */
	if(endptr) *endptr = (char*)nptr;
	return 0;
}
