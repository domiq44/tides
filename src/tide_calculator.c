/*
 * tide_calculator.c
 * Rôle : interface CLI du programme principal. Parsing des arguments
 *        (date, lieu ou intervalle lunitidal ou coordonnées), appel du
 *        calcul de marée et affichage des résultats avec avertissement
 *        sur la précision du modèle simplifié.
 */

#include "tide_calculator.h"
#include "date.h"
#include "location.h"
#include "tide.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_location_name(const char* arg) { return location_find_by_name(arg) != NULL; }

static double parse_interval_or_default(const char* arg, const Location** out_location) {
    if (is_location_name(arg)) {
        *out_location = location_find_by_name(arg);
        return -1.0; /* signal: use location's default interval */
    }
    *out_location = location_default();
    char* end = NULL;
    double val = strtod(arg, &end);
    if (end == arg) {
        return -1.0;
    }
    return val;
}

void tide_calculator_print_usage(const char* program_name) {
    printf("Usage: %s YYYY-MM-DD [lieu | intervalle_lunitidal_en_heures]\n", program_name);
    printf("  YYYY-MM-DD                         Date for which to compute tide times\n");
    printf("  lieu                               Station de marée (Brest, Cherbourg, Le Havre, Marseille)\n");
    printf("  intervalle_lunitidal_en_heures     Heures entre le transit lunaire et la marée haute (défaut: celui du "
           "lieu)\n");
    printf("\nLieux supports :\n");
    for (int i = 0; locations[i].name != NULL; i++) {
        printf("  - %s (intervalle lunitidal par défaut: %.1f h)\n", locations[i].name,
               locations[i].default_lunitidal_interval_hours);
    }
}

int tide_calculator_run(int argc, char** argv) {
    if (argc < 2) {
        tide_calculator_print_usage(argv[0]);
        return 1;
    }

    Date date;
    if (date_parse(argv[1], &date) != 0 || !date_is_valid(&date)) {
        fprintf(stderr, "Invalid date: %s (expected YYYY-MM-DD)\n", argv[1]);
        return 1;
    }

    const Location* location = location_default();
    double interval_override = -1.0;

    if (argc >= 3) {
        if (strchr(argv[2], ',') != NULL) {
            char* end = NULL;
            double lat = strtod(argv[2], &end);
            double lon = strtod(end + 1, NULL);
            location = location_from_coordinates(lat, lon);
            interval_override = -1.0;
        } else {
            interval_override = parse_interval_or_default(argv[2], &location);
        }
    }

    TideTimes tides;
    tide_compute_with_interval(&date, location, interval_override, &tides);

    double interval = (interval_override >= 0.0) ? interval_override : location->default_lunitidal_interval_hours;

    printf("Date: %04d-%02d-%02d\n", date.year, date.month, date.day);
    printf("Lieu: %s\n", location->name);
    printf("Lunitidal interval: %.2f h\n", interval);
    printf("High tide 1: %02d:%02d\n", tides.high_tide_1.hour, tides.high_tide_1.minute);
    printf("Low tide 1:  %02d:%02d\n", tides.low_tide_1.hour, tides.low_tide_1.minute);
    printf("High tide 2: %02d:%02d\n", tides.high_tide_2.hour, tides.high_tide_2.minute);
    printf("Low tide 2:  %02d:%02d\n", tides.low_tide_2.hour, tides.low_tide_2.minute);
    printf("Coefficient de marée: %d\n", tides.coefficient);
    printf("\nAVERTISSEMENT: modèle d'équilibre statique simplifié.\n");
    printf("  Erreur pouvant atteindre plusieurs heures selon le lieu et la date.\n");
    printf("  NE PAS utiliser pour la navigation. Consultez les tables officielles\n");
    printf("  (SHOM pour la France, NOAA pour les États-Unis, etc.).\n");
    return 0;
}
