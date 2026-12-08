/*
 * coefficient.h
 * Rôle : déclaration de coefficient_moon_age() (âge de la Lune depuis
 *        la nouvelle lune de référence) et coefficient_compute()
 *        (coefficient de marée compris entre 20 et 120).
 */

#ifndef COEFFICIENT_H
#define COEFFICIENT_H

#include "date.h"

/* Retourne l'age de la Lune en jours pour la date donnee.
   L'age varie de 0 (nouvelle lune) a 29.53 (cycle synodique). */
double coefficient_moon_age(const Date* date);

/* Retourne le coefficient de marée pour la date donnee.
   Le coefficient varie de 20 (morte-eau) a 120 (vive-eau).
   Si date est NULL, retourne 0 (valeur hors plage, sentinel d'erreur). */
int coefficient_compute(const Date* date);

#endif
