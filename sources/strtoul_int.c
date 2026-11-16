#include <limits.h>
#include <stdlib.h>
#include <errno.h>
#include "lib.h"

#define ISSPACE(c) (((c) == ' ') || ((c) == '\t') || ((c) == '\n') || ((c) == '\r') || ((c) == '\v') || ((c) == '\f'))
#define ISDIGIT(c) ((c) >= '0' && (c) <= '9')
#define ISXDIGIT(c) (ISDIGIT(c) || (((c) & ~0x20) >= 'A' && ((c) & ~0x20) <= 'F'))
static inline
unsigned long __mul32 (long in, long mul, char *overflow) {
	unsigned long ret;
	__asm__(
	"	clr.l		%0				\n" /* ret = 0									*/
	"	bra		2f			\n"
	"1:							\n" /* }											*/
	"	lsr.l		#1, %3		\n" /* mul >>= 1								*/
	"	beq		3f			\n" /* if (mul == 0) goto end; 			*/

	"	add.l		%2, %2		\n" /* in <<= 1;								*/
	"	bcs		4f			\n" /* overflow?	goto overfl;			*/
	"2:							\n"
	"	btst.l	#0, %3		\n" /* if (mul & 0x01) {					*/
	"	beq		1b			\n"
	"	add.l		%2, %0		\n" /*   ret = ret + in;					*/
	"	bcc		1b			\n" /*   if(!overflow) goto loop;		*/
	"4:						\n"
	"	scs		%1				\n"
	"3:							\n"
	: "=d"(ret), "+g"(*overflow), "+d"(in) ,"+d"(mul)
	);
	return ret;
}

static inline
unsigned long __add32 (long in, long add, char *overflow) {

	__asm__(
	"	add.l		%2, %0		\n"
	"	bcc		1f			\n"
	"	st			%1				\n"
	"1:						\n"
	: "+d"(in), "+g"(*overflow)
	: "g"(add)
	);
	return in;
}

unsigned long __strtoul_internal(const char *nptr, char **endptr, int base, int *sign) {
	unsigned long ret = 0;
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
				ret = __mul32(ret, base, &overflow);
			ret = __add32(ret, val, &overflow);
		}
	}
	if(ret_ok) {
		if(endptr) *endptr = (char*)ptr;
		if(overflow) {
			*sign |= STRTOUL_OVERFLOW;
			__set_errno(ERANGE);
			return ULONG_MAX;
		}
		return ret;
	}
error:
	/* no conversion performed */
	if(endptr) *endptr = (char*)nptr;
	return 0;
}
