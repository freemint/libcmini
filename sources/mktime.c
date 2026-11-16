#include <time.h>
#include <sys/time.h>


/* days from 1970-01-01 to the given date (proleptic Gregorian calendar), month is 1..12 */
static long days_from_civil(long y, int m, int d)
{
    long era;
    long yoe;
    long doy;
    long doe;

    if (m <= 2)
        --y;

    era = (y >= 0 ? y : y - 399) / 400;
    yoe = y - era * 400;                                   /* [0, 399] */
    doy = (153L * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1; /* [0, 365] */
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;           /* [0, 146096] */

    return era * 146097L + doe - 719468L;
}


/*
 * Convert local time to calendar time. Like the C standard requires, the
 * fields may be outside of their normal ranges; they are normalized, and
 * tm_wday and tm_yday are set.
 */
time_t mktime(struct tm *tm)
{
    long year;
    long mon;
    long days;
    time_t t;

    tzset();

    /* bring the month into 0..11 first, it is needed to look up the days */
    year = tm->tm_year + 1900L;
    mon  = tm->tm_mon;
    year += mon / 12;
    mon  %= 12;

    if (mon < 0) {
        mon += 12;
        --year;
    }

    /* tm_mday, tm_hour, tm_min and tm_sec may be out of range, the arithmetic handles that */
    days = days_from_civil(year, (int)mon + 1, 1) + (tm->tm_mday - 1L);
    t    = ((days * 24L + tm->tm_hour) * 60L + tm->tm_min) * 60L + tm->tm_sec + timezone;

    /* normalize the structure and set tm_wday and tm_yday */
    *tm = *localtime(&t);
    tm->tm_isdst = 0;   /* daylight saving time is not supported */

    return t;
}
