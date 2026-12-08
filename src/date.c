/*
 * date.c
 * Rôle : implémentation du parsing strict de dates au format
 *        YYYY-MM-DD, de la validation calendaire (années bissextiles
 *        comprises) et du calcul du nombre de jours depuis 1970-01-01
 *        (algorithme de Howard Hinnant).
 */

#include "date.h"
#include <stdio.h>
#include <string.h>

static long days_from_civil(int y, unsigned m, unsigned d) {
    y -= (m <= 2);
    long era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = (unsigned)(y - era * 400);
    unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (long)doe - 719468;
}

static int is_leap(int year) { return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); }

static int days_in_month(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days[month - 1];
}

int date_parse(const char* str, Date* out) {
    if (str == NULL || out == NULL) {
        return -1;
    }
    size_t len = strlen(str);
    if (len != 10) {
        return -1;
    }
    if (str[4] != '-' || str[7] != '-') {
        return -1;
    }
    int y = (str[0] - '0') * 1000 + (str[1] - '0') * 100 + (str[2] - '0') * 10 + (str[3] - '0');
    int m = (str[5] - '0') * 10 + (str[6] - '0');
    int d = (str[8] - '0') * 10 + (str[9] - '0');
    if (y < 1900 || y > 2100) {
        return -1;
    }
    if (m < 1 || m > 12) {
        return -1;
    }
    if (d < 1 || d > days_in_month(y, m)) {
        return -1;
    }
    out->year = y;
    out->month = m;
    out->day = d;
    return 0;
}

int date_is_valid(const Date* d) {
    if (d == NULL) {
        return 0;
    }
    if (d->year < 1900 || d->year > 2100) {
        return 0;
    }
    if (d->month < 1 || d->month > 12) {
        return 0;
    }
    if (d->day < 1 || d->day > days_in_month(d->year, d->month)) {
        return 0;
    }
    return 1;
}

int date_is_leap_year(int year) { return is_leap(year); }

long date_days_since_epoch(const Date* d) { return days_from_civil(d->year, (unsigned)d->month, (unsigned)d->day); }

int date_from_days(long days_since_epoch, Date* out) {
    if (out == NULL) {
        return -1;
    }
    long z = days_since_epoch + 719468;
    long era = (z >= 0 ? z : z - 146096) / 146097;
    unsigned doe = (unsigned)(z - era * 146097);
    unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long y = (long)yoe + era * 400;
    unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    unsigned mp = (5 * doy + 2) / 153;
    unsigned d = doy - (153 * mp + 2) / 5 + 1;
    unsigned m = mp < 10 ? mp + 3 : mp - 9;
    if (m <= 2) {
        y += 1;
    }
    if (y < 1900 || y > 2100) {
        return -1;
    }
    out->year = (int)y;
    out->month = (int)m;
    out->day = (int)d;
    return 0;
}
