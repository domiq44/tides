/*
 * coefficient.c
 * Rôle : calcul de l'âge de la Lune (jours depuis la nouvelle lune de
 *        référence du 6 janvier 2000) et du coefficient de marée (20
 *        à 120) par fonction cosinusoïdale sur le cycle synodique.
 */

#include "coefficient.h"
#include "constants.h"
#include "date.h"
#include <math.h>
#include <stddef.h>

/* Date de reference : nouvelle lune du 6 janvier 2000. */
static Date reference_new_moon(void) {
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 6;
    return d;
}

double coefficient_moon_age(const Date* date) {
    if (date == NULL) {
        return 0.0;
    }
    Date ref = reference_new_moon();
    long days = date_days_since_epoch(date) - date_days_since_epoch(&ref);
    double age = (double)days;
    age = fmod(age, SYNODIC_MONTH);
    if (age < 0.0) {
        age += SYNODIC_MONTH;
    }
    return age;
}

int coefficient_compute(const Date* date) {
    if (date == NULL) {
        return 0;
    }
    double age = coefficient_moon_age(date);
    double coeff = 20.0 + 100.0 * (1.0 + cos(2.0 * M_PI * age / SYNODIC_MONTH)) / 2.0;
    int result = (int)lround(coeff);
    if (result < 20) {
        result = 20;
    }
    if (result > 120) {
        result = 120;
    }
    return result;
}
