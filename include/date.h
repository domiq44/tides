/*
 * date.h
 * Rôle : définition de la structure Date et des fonctions de parsing,
 *        validation et calcul de jours depuis l'époque (1970-01-01).
 */

#ifndef DATE_H
#define DATE_H

typedef struct {
    int year;
    int month;
    int day;
} Date;

/* Parses a date string in YYYY-MM-DD format. Returns 0 on success, -1 on failure. */
int date_parse(const char* str, Date* out);

/* Returns 1 if the date is valid, 0 otherwise. */
int date_is_valid(const Date* d);

/* Returns 1 if the year is a leap year, 0 otherwise. */
int date_is_leap_year(int year);

/* Returns the number of days since 1970-01-01 (day 0). */
long date_days_since_epoch(const Date* d);

/* Converts days since 1970-01-01 to a Date. Returns 0 on success, -1 on failure. */
int date_from_days(long days_since_epoch, Date* out);

#endif
