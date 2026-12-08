/*
 * tide.h
 * Rôle : définition des structures TideTime et TideTimes, et déclaration
 *        de tide_compute() qui calcule les quatre marées du jour par
 *        superposition harmonique des constituants lunaires (M2) et
 *        solaires (S2).
 */

#ifndef TIDE_H
#define TIDE_H

#include "date.h"
#include "location.h"

typedef struct {
    int hour;
    int minute;
} TideTime;

typedef struct {
    TideTime high_tide_1;
    TideTime low_tide_1;
    TideTime high_tide_2;
    TideTime low_tide_2;
    int coefficient; /* coefficient de marée (20-120) */
} TideTimes;

/* Computes tide times for the given date and location.
   Uses the location's default lunitidal interval. */
void tide_compute(const Date* date, const Location* location, TideTimes* out);

/* Computes tide times with an optional lunitidal interval override (hours).
   If interval_override_hours is negative, the location's default interval is used. */
void tide_compute_with_interval(const Date* date, const Location* location, double interval_override_hours,
                                TideTimes* out);

#endif
