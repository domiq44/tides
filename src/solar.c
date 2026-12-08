/*
 * solar.c
 * Rôle : calcul du transit solaire (midi solaire moyen avec équation du
 *        temps) et du facteur d'amplitude de la marée solaire (S2) par
 *        rapport à la marée lunaire (M2), variable selon l'âge de la
 *        Lune (vive-eau / morte-eau).
 */

#include "solar.h"
#include "coefficient.h"
#include "constants.h"
#include "date.h"
#include <math.h>
#include <stddef.h>

#define SOLAR_DAY_MINUTES 1440.0
#define SOLAR_TRANSIT_REFERENCE 720.0 /* 12:00 midi solaire moyen */

/* Retourne le jour dans l'annee (1-366) pour une date donnee. */
static int day_of_year(const Date* d) {
    static const int cum_days[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
    int doy = cum_days[d->month - 1] + d->day;
    if (d->month > 2 && date_is_leap_year(d->year)) {
        doy += 1;
    }
    return doy;
}

/* Equation du temps approximative (en minutes) pour un jour donne.
   Formule simplifiee basee sur le jour de l'annee. */
static double equation_of_time_minutes(int doy) {
    double b = (2.0 * M_PI * (doy - 81)) / 365.0;
    return 9.87 * sin(2.0 * b) - 7.53 * cos(b) - 1.5 * sin(b);
}

double solar_transit_minutes_of_day(long days_since_epoch) {
    Date d;
    if (date_from_days(days_since_epoch, &d) != 0) {
        return 0.0;
    }
    int doy = day_of_year(&d);
    double eot = equation_of_time_minutes(doy);
    double t = SOLAR_TRANSIT_REFERENCE + eot;
    t = fmod(t, SOLAR_DAY_MINUTES);
    if (t < 0.0) {
        t += SOLAR_DAY_MINUTES;
    }
    return t;
}

double solar_amplitude_factor(const Date* date) {
    if (date == NULL) {
        return 0.0;
    }
    double age = coefficient_moon_age(date);
    /* Periode de demi-cycle synodique : alignement (vive-eau) a la nouvelle
       et pleine lune, quadrature (morte-eau) aux quartiers. */
    double k = 0.46 * (1.0 + cos(4.0 * M_PI * age / SYNODIC_MONTH)) / 2.0;
    if (k < 0.0) {
        k = 0.0;
    }
    if (k > 0.46) {
        k = 0.46;
    }
    return k;
}
