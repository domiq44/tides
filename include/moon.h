/*
 * moon.h
 * Rôle : déclaration de moon_transit_minutes_of_day() pour calculer
 *        le moment du transit lunaire (culmination) en minutes après minuit.
 */

#ifndef MOON_H
#define MOON_H

#include "date.h"

/* Returns the time of moon transit (culmination) in minutes after midnight
   [0, 1440) for the given number of days since 1970-01-01. */
double moon_transit_minutes_of_day(long days_since_epoch);

#endif
