/*
 * html_report_cli.c
 * Rôle : interface CLI de l'outil tides_html. Parsing des arguments,
 *        calcul des marées et génération du rapport HTML via
 *        html_report_generate().
 */

#include "html_report_cli.h"
#include "date.h"
#include "html_report.h"
#include "location.h"
#include "tide.h"
#include "tide_calculator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void html_report_cli_print_usage(const char* program_name) {
    printf("Usage: %s YYYY-MM-DD [lieu | intervalle] [fichier_sortie.html]\n", program_name);
    printf("  YYYY-MM-DD   Date pour laquelle calculer les marées\n");
    printf("  lieu         Station de marée (Brest, Cherbourg, Le Havre, Marseille)\n");
    printf("  intervalle   Intervalle lunitidal en heures (défaut: celui du lieu)\n");
    printf("  fichier_sortie.html  Chemin du fichier HTML de sortie (défaut: tide_report.html)\n");
}

int html_report_cli_run(int argc, char** argv) {
    if (argc < 2) {
        html_report_cli_print_usage(argv[0]);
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
        const Location* found = location_find_by_name(argv[2]);
        if (found != NULL) {
            location = found;
        } else {
            char* end = NULL;
            double val = strtod(argv[2], &end);
            if (end != argv[2]) {
                interval_override = val;
            }
        }
    }

    TideTimes tides;
    tide_compute_with_interval(&date, location, interval_override, &tides);

    const char* out_path = "tide_report.html";
    if (argc >= 4) {
        out_path = argv[3];
    }

    int rc = html_report_generate(&date, location, &tides, out_path);
    if (rc != 0) {
        fprintf(stderr, "Erreur lors de la génération du rapport HTML.\n");
        return 1;
    }

    printf("Rapport HTML généré : %s\n", out_path);
    printf("Ouvrez-le dans un navigateur pour visualiser les données et le graphique.\n");
    return 0;
}
