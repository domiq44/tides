/*
 * html_report.h
 * Rôle : déclaration de html_report_generate() qui produit un rapport
 *        HTML avec données d'entrée, données de sortie et graphique
 *        de marée (Chart.js) sur la journée.
 */

#ifndef HTML_REPORT_H
#define HTML_REPORT_H

#include "date.h"
#include "location.h"
#include "tide.h"

/* Génère un rapport HTML dans le fichier indiqué par path.
   Le rapport contient les données d'entrée, les données de sortie
   et un graphique de la marée sur la journée.
   Retourne 0 en cas de succès, -1 sinon. */
int html_report_generate(const Date* date, const Location* location, const TideTimes* tides, const char* path);

#endif
