/*
 * solar.h
 * Rôle : déclaration des fonctions liées à l'astre solaire : transit
 *        solaire (midi moyen avec équation du temps) et facteur
 *        d'amplitude de la marée solaire (S2) par rapport à M2.
 */

#ifndef SOLAR_H
#define SOLAR_H

#include "date.h"

/* Retourne le moment du transit solaire (culmination du Soleil) en minutes
   après minuit [0, 1440) pour le nombre de jours donné depuis 1970-01-01.
   Inclut une approximation de l'equation du temps. */
double solar_transit_minutes_of_day(long days_since_epoch);

/* Retourne le facteur d'amplitude de la marée solaire (S2) par rapport a la
   marée lunaire (M2) pour la date donnee.
   Valeur proche de 0 en morte-eau (quadrature), proche de 0.46 en vive-eau
   (nouvelle/pleine lune). */
double solar_amplitude_factor(const Date* date);

#endif
