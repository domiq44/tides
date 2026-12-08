/*
 * moon.c
 * Rôle : calcul du transit lunaire (culmination) en minutes après minuit
 *        à partir d'une date de référence (1970-01-01 à 12:00) et d'une
 *        dérive quotidienne de 50,467 minutes (jour lunaire).
 */

#include "moon.h"
#include <math.h>

#define REFERENCE_TRANSIT_MINUTES 720.0 /* 12:00 on 1970-01-01 */
#define LUNAR_DAY_MINUTES 1490.467      /* ~24h50m between successive transits */
#define SOLAR_DAY_MINUTES 1440.0

double moon_transit_minutes_of_day(long days_since_epoch) {
    double drift = (LUNAR_DAY_MINUTES - SOLAR_DAY_MINUTES) * (double)days_since_epoch;
    double m = REFERENCE_TRANSIT_MINUTES + drift;
    m = fmod(m, SOLAR_DAY_MINUTES);
    if (m < 0.0) {
        m += SOLAR_DAY_MINUTES;
    }
    return m;
}
