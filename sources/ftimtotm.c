/*
 * ftimtotm.c
 *
 *  Created on: 25.07.2019
 *      Author: og
 */

#include <ext.h>
#include <time.h>


static int get_yearday(const struct tm* tm);
static int get_weekday(const struct tm* tm);


struct tm*
ftimtotm(struct ftime* f)
{
	static struct tm tm;

	tm.tm_hour  = f->ft_hour;
	tm.tm_min   = f->ft_min;
	tm.tm_sec   = f->ft_tsec  * 2;
	tm.tm_year  = f->ft_year  + 80;
	tm.tm_mon   = f->ft_month - 1;
	tm.tm_mday  = f->ft_day;
	tm.tm_isdst = -1;

	/* yearday first! */
	tm.tm_yday  = get_yearday(&tm);
	tm.tm_wday  = get_weekday(&tm);

	return &tm;
}


#define is_leap(y)  ((y) % 4 == 0 && ((y) % 100 != 0 || (y) % 400 == 0))

/* number of leap years from year 1 up to and including year y */
#define leap_years_until(y)  ((y) / 4 - (y) / 100 + (y) / 400)


static int
get_yearday(const struct tm* tm)
{
	extern const int _month_days[]; /* defined in gmtime.c */
	register int m;
	const int leap_year = is_leap(1900 + tm->tm_year);
	int yday;

	/* tm_yday counts from 0 */
	yday = tm->tm_mday - 1;

	for (m = 0; m < tm->tm_mon; ++m) {
		yday += _month_days[m];

		if (m == 1 && leap_year) {
			++yday;
		}
	}

	return yday;
}


static int
get_weekday(const struct tm* tm)
{
	/* Caution: This function relies on tm->tm_yday, so make sure to set that first! */

	const int year = 1900 + tm->tm_year;
	long days;

	/* days since Thursday, January 1st 1970 */
	days = 365L * (year - 1970) + (leap_years_until(year - 1) - leap_years_until(1969)) + tm->tm_yday;

	return (int)((4 + days) % 7);
}
