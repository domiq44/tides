/*
 * evaluation_cli.c
 * Rôle : interface CLI de l'outil d'évaluation tides_eval. Chargement
 *        des références, évaluation de chaque entrée, affichage du
 *        rapport de précision et export optionnel vers CSV.
 */

#include "evaluation_cli.h"
#include "evaluation.h"
#include <stdio.h>
#include <stdlib.h>

void evaluation_cli_print_usage(const char* program_name) {
    printf("Usage: %s <fichier_references.csv> [rapport_sortie.csv]\n", program_name);
    printf("  fichier_references.csv  Fichier CSV des marées de référence\n");
    printf("  rapport_sortie.csv      Fichier de rapport de précision en sortie (optionnel)\n");
    printf("\nFormat du fichier de référence :\n");
    printf("  date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle\n");
    printf("  Exemple : 2024-01-15,Brest,0815,1430\n");
}

int evaluation_cli_run(int argc, char** argv) {
    if (argc < 2) {
        evaluation_cli_print_usage(argv[0]);
        return 1;
    }

    const char* ref_path = argv[1];
    const char* report_path = (argc >= 3) ? argv[2] : NULL;

    ReferenceTide* refs = NULL;
    int count = evaluation_load_references(ref_path, &refs);
    if (count < 0) {
        fprintf(stderr, "Impossible de charger le fichier de référence: %s\n", ref_path);
        return 1;
    }
    if (count == 0) {
        fprintf(stderr, "Aucune référence valide trouvée dans %s\n", ref_path);
        return 1;
    }

    EvaluationResult* results = calloc((size_t)count, sizeof(EvaluationResult));
    if (results == NULL) {
        evaluation_free_references(refs);
        fprintf(stderr, "Erreur d'allocation mémoire.\n");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        evaluation_evaluate(&refs[i], &results[i]);
    }

    evaluation_print_report(results, count);

    if (report_path != NULL) {
        evaluation_write_report(report_path, results, count);
        printf("Rapport écrit dans %s\n", report_path);
    }

    free(results);
    evaluation_free_references(refs);
    return 0;
}
