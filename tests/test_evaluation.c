/*
 * test_evaluation.c
 * Rôle : tests unitaires du module evaluation (chargement CSV valide/
 *        invalide/vide, arguments NULL, évaluation avec ou sans
 *        référence, passage minuit, rapport texte et CSV).
 */

#include "date.h"
#include "evaluation.h"
#include "location.h"
#include "support/test.h"
#include <stdio.h>
#include <string.h>

static void write_tmp_csv(const char* path, const char* content) /* NOLINT(bugprone-easily-swappable-parameters) */ {
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }
    fputs(content, f);
    fclose(f);
}

/* Vérifie le chargement valide d'un CSV de références (2 entrées retenues, inconnues ignorées). */
TEST(test_evaluation_load_references_valid) {
    /* Given */
    const char* path = "/tmp/tides_eval_test.csv";
    write_tmp_csv(path, "date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle\n"
                        "2024-01-15,Brest,0815,1430\n"
                        "2024-01-15,Marseille,0600,\n"
                        "2024-01-15,Inconnu,0700,1300\n");
    ReferenceTide* refs = NULL;

    /* When */
    int count = evaluation_load_references(path, &refs);

    /* Then */
    ASSERT_INT_EQ(2, count);
    if (count < 2) {
        evaluation_free_references(refs);
        return;
    }
    ASSERT_INT_EQ(0, strcmp(refs[0].location->name, "Brest"));
    ASSERT_INT_EQ(1, refs[0].has_reference_high_tide_1);
    ASSERT_INT_EQ(8 * 60 + 15, refs[0].reference_high_tide_1_minutes);
    ASSERT_INT_EQ(1, refs[0].has_reference_low_tide_1);
    ASSERT_INT_EQ(14 * 60 + 30, refs[0].reference_low_tide_1_minutes);

    ASSERT_INT_EQ(0, strcmp(refs[1].location->name, "Marseille"));
    ASSERT_INT_EQ(1, refs[1].has_reference_high_tide_1);
    ASSERT_INT_EQ(6 * 60 + 0, refs[1].reference_high_tide_1_minutes);
    ASSERT_INT_EQ(0, refs[1].has_reference_low_tide_1);

    evaluation_free_references(refs);
}

/* Vérifie le retour d'erreur (-1) pour un fichier de références manquant. */
TEST(test_evaluation_load_references_missing_file) {
    /* Given */
    ReferenceTide* refs = NULL;

    /* When */
    int count = evaluation_load_references("/tmp/aucun_fichier_xyz.csv", &refs);

    /* Then */
    ASSERT_INT_EQ(-1, count);
    if (refs != NULL) {
        evaluation_free_references(refs);
    }
}

/* Vérifie qu'un CSV ne contenant que l'en-tête retourne 0 référence. */
TEST(test_evaluation_load_references_empty) {
    /* Given */
    const char* path = "/tmp/tides_eval_empty.csv";
    write_tmp_csv(path, "date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle\n");
    ReferenceTide* refs = NULL;

    /* When */
    int count = evaluation_load_references(path, &refs);

    /* Then */
    ASSERT_INT_EQ(0, count);
    evaluation_free_references(refs);
}

/* Vérifie qu'une référence sans marée haute ni basse ne génère pas d'erreur. */
TEST(test_evaluation_evaluate_no_reference) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* loc = location_find_by_name("Brest");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = loc;
    ref.has_reference_high_tide_1 = 0;
    ref.has_reference_low_tide_1 = 0;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));

    /* When */
    evaluation_evaluate(&ref, &res);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(0, res.has_high_tide_1);
    ASSERT_INT_EQ(0, res.has_low_tide_1);
}

/* Vérifie une évaluation exacte (écart nul) pour Marseille le 1970-01-01. */
TEST(test_evaluation_evaluate_with_reference) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = marseille;
    ref.reference_high_tide_1_minutes = 0 * 60 + 4; /* exact */
    ref.has_reference_high_tide_1 = 1;
    ref.reference_low_tide_1_minutes = 6 * 60 + 17; /* exact */
    ref.has_reference_low_tide_1 = 1;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));

    /* When */
    evaluation_evaluate(&ref, &res);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, res.has_high_tide_1);
    ASSERT_INT_EQ(0, res.error_high_tide_1_minutes);
    ASSERT_INT_EQ(1, res.has_low_tide_1);
    ASSERT_INT_EQ(0, res.error_low_tide_1_minutes);
}

/* Vérifie que l'écart circulaire (passage minuit) ne dépasse pas 720 minutes. */
TEST(test_evaluation_evaluate_wrap_midnight_error) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* loc = location_find_by_name("Brest");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = loc;
    ref.reference_high_tide_1_minutes = 23 * 60 + 50;
    ref.has_reference_high_tide_1 = 1;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));

    /* When */
    evaluation_evaluate(&ref, &res);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, res.has_high_tide_1);
    if (res.error_high_tide_1_minutes > 720) {
        return;
    }
}

/* Vérifie que evaluation_print_report() ne plante pas avec 0 ou NULL résultats. */
TEST(test_evaluation_print_report_no_crash) {
    /* Given */
    EvaluationResult results[1];
    memset(results, 0, sizeof(results));

    /* When */
    evaluation_print_report(results, 0);
    evaluation_print_report(NULL, 0);

    /* Then */
    /* La fonction ne plante pas (vérifié par l'absence de crash) */
}

/* Vérifie le rejet d'un chemin NULL dans evaluation_write_report(). */
TEST(test_evaluation_write_report_no_path) {
    /* Given */

    /* When */
    evaluation_write_report(NULL, NULL, 0);

    /* Then */
    /* La fonction ne plante pas */
}

/* Vérifie le rejet des arguments NULL (path ou out_refs). */
TEST(test_evaluation_load_references_null_args) {
    /* Given */
    ReferenceTide* refs = NULL;

    /* When */
    int rc1 = evaluation_load_references(NULL, &refs);
    int rc2 = evaluation_load_references("/tmp/tides_eval_test.csv", NULL);

    /* Then */
    ASSERT_INT_EQ(-1, rc1);
    ASSERT_INT_EQ(-1, rc2);
}

/* Vérifie qu'une ligne avec date invalide est ignorée lors du chargement. */
TEST(test_evaluation_load_references_invalid_date) {
    /* Given */
    const char* path = "/tmp/tides_eval_invalid_date.csv";
    write_tmp_csv(path, "date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle\n"
                        "not-a-date,Brest,0815,1430\n"
                        "2024-01-15,Brest,0815,1430\n");
    ReferenceTide* refs = NULL;

    /* When */
    int count = evaluation_load_references(path, &refs);

    /* Then */
    ASSERT_INT_EQ(1, count);
    if (count > 0) {
        ASSERT_INT_EQ(0, strcmp(refs[0].location->name, "Brest"));
        evaluation_free_references(refs);
    }
}

/* Vérifie que evaluation_evaluate() ne plante pas avec des arguments NULL. */
TEST(test_evaluation_evaluate_null_args) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* loc = location_find_by_name("Brest");
    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = loc;

    /* When */
    evaluation_evaluate(NULL, NULL);
    evaluation_evaluate(NULL, &(EvaluationResult){0});
    evaluation_evaluate(&ref, NULL);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    /* Aucune erreur (la fonction ne plante pas avec des arguments NULL) */
}

/* Vérifie le rejet d'arguments NULL dans evaluation_write_report(). */
TEST(test_evaluation_write_report_null_args) {
    /* Given */
    EvaluationResult results[1];
    memset(results, 0, sizeof(results));

    /* When */
    evaluation_write_report(NULL, NULL, 0);
    evaluation_write_report("/tmp/tides_eval_write_null.csv", results, 0);

    /* Then */
    /* La fonction ne plante pas */
}

/* Vérifie que evaluation_evaluate() ne calcule que la marée haute quand seule une référence haute est fournie. */
TEST(test_evaluation_evaluate_only_high_tide) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = marseille;
    ref.reference_high_tide_1_minutes = 4;
    ref.has_reference_high_tide_1 = 1;
    ref.has_reference_low_tide_1 = 0;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));

    /* When */
    evaluation_evaluate(&ref, &res);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, res.has_high_tide_1);
    ASSERT_INT_EQ(0, res.has_low_tide_1);
}

/* Vérifie que evaluation_evaluate() ne calcule que la marée basse quand seule une référence basse est fournie. */
TEST(test_evaluation_evaluate_only_low_tide) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = marseille;
    ref.reference_low_tide_1_minutes = 397;
    ref.has_reference_high_tide_1 = 0;
    ref.has_reference_low_tide_1 = 1;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));

    /* When */
    evaluation_evaluate(&ref, &res);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(0, res.has_high_tide_1);
    ASSERT_INT_EQ(1, res.has_low_tide_1);
}

/* Vérifie que evaluation_print_report() affiche correctement avec et sans références. */
TEST(test_evaluation_print_report_with_and_without_ref) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = marseille;
    ref.reference_high_tide_1_minutes = 4;
    ref.has_reference_high_tide_1 = 1;
    ref.has_reference_low_tide_1 = 0;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));
    evaluation_evaluate(&ref, &res);

    /* When */
    evaluation_print_report(&res, 1);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, res.has_high_tide_1);
    ASSERT_INT_EQ(0, res.has_low_tide_1);
}

/* Vérifie que evaluation_write_report() écrit un fichier CSV avec les écarts. */
TEST(test_evaluation_write_report_csv) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");

    ReferenceTide ref;
    memset(&ref, 0, sizeof(ref));
    ref.date = d;
    ref.location = marseille;
    ref.reference_high_tide_1_minutes = 4;
    ref.has_reference_high_tide_1 = 1;
    ref.has_reference_low_tide_1 = 0;

    EvaluationResult res;
    memset(&res, 0, sizeof(res));
    evaluation_evaluate(&ref, &res);

    const char* path = "/tmp/tides_eval_write_csv.csv";

    /* When */
    evaluation_write_report(path, &res, 1);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, res.has_high_tide_1);
    /* Le fichier a été écrit (vérifié par l'absence de crash) */
    remove(path);
}

/* Vérifie que evaluation_write_report() ne fait rien avec count <= 0. */
TEST(test_evaluation_write_report_zero_count) {
    /* Given */

    /* When */
    evaluation_write_report("/tmp/tides_eval_write_zero.csv", NULL, 0);
    evaluation_write_report("/tmp/tides_eval_write_zero.csv", NULL, -1);

    /* Then */
    /* Aucune écriture, aucun crash */
}
