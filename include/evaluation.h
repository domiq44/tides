/*
 * evaluation.h
 * Rôle : définition des structures ReferenceTide et EvaluationResult,
 *        et déclaration des fonctions de chargement de références CSV,
 *        d'évaluation (calcul vs référence), de rapport texte et CSV.
 */

#ifndef EVALUATION_H
#define EVALUATION_H

#include "date.h"
#include "location.h"
#include "tide.h"

typedef struct {
    Date date;
    const Location* location;
    int reference_high_tide_1_minutes; /* marée haute 1 de référence (min depuis minuit) */
    int has_reference_high_tide_1;
    int reference_low_tide_1_minutes; /* marée basse 1 de référence (min depuis minuit) */
    int has_reference_low_tide_1;
} ReferenceTide;

/* Résultat de comparaison pour une entrée de référence. */
typedef struct {
    const ReferenceTide* ref;
    TideTimes computed;
    int error_high_tide_1_minutes; /* écart absolu en minutes */
    int error_low_tide_1_minutes;  /* écart absolu en minutes */
    int has_high_tide_1;
    int has_low_tide_1;
} EvaluationResult;

/* Charge les données de référence depuis un fichier CSV.
   Format attendu : YYYY-MM-DD,nom_lieu,heure_mh1_reelle_hhmm,heure_bm1_reelle_hhmm
   Les champs heure peuvent être vides. Retourne le nombre d'entrées chargées. */
int evaluation_load_references(const char* path, ReferenceTide** out_refs);

/* Évalue une entrée de référence contre le calcul du programme. */
void evaluation_evaluate(const ReferenceTide* ref, EvaluationResult* out);

/* Libère le tableau de références. */
void evaluation_free_references(ReferenceTide* refs);

/* Affiche un rapport de synthèse sur les résultats. */
void evaluation_print_report(const EvaluationResult* results, int count);

/* Écrit le rapport de synthèse vers un fichier. */
void evaluation_write_report(const char* path, const EvaluationResult* results, int count);

#endif
