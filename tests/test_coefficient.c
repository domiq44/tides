/*
 * test_coefficient.c
 * Rôle : tests unitaires du module coefficient (âge de la Lune,
 *        coefficient de marée, clamping des bornes, arguments NULL).
 */

#include "coefficient.h"
#include "date.h"
#include "support/test.h"

/* Vérifie que coefficient_moon_age() retourne 0.0 pour un argument NULL. */
TEST(test_coefficient_moon_age_null_date) {
    /* Given */

    /* When */
    double age = coefficient_moon_age(NULL);

    /* Then */
    ASSERT_INT_EQ(1, age == 0.0);
}

/* Vérifie que coefficient_compute() retourne 0 pour un argument NULL. */
TEST(test_coefficient_compute_null_date) {
    /* Given */

    /* When */
    int coeff = coefficient_compute(NULL);

    /* Then */
    ASSERT_INT_EQ(0, coeff);
}

/* Vérifie que l'âge de la Lune est 0 le jour de la nouvelle lune de référence (6 janvier 2000). */
TEST(test_coefficient_moon_age_reference_date) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 6;

    /* When */
    double age = coefficient_moon_age(&d);

    /* Then */
    ASSERT_INT_EQ(1, age >= 0.0 && age < 1.0);
}

/* Vérifie que le coefficient est compris entre 20 et 120 pour une date quelconque. */
TEST(test_coefficient_compute_in_range) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);

    /* When */
    int coeff = coefficient_compute(&d);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, coeff >= 20 && coeff <= 120);
}

/* Vérifie que le coefficient vaut 120 (vive-eau, nouvelle lune) le 6 janvier 2000. */
TEST(test_coefficient_compute_new_moon) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 6;

    /* When */
    int coeff = coefficient_compute(&d);

    /* Then */
    ASSERT_INT_EQ(1, coeff == 120);
}

/* Vérifie que le coefficient vaut 20 (morte-eau, quartier) environ 14-15 jours après la nouvelle lune. */
TEST(test_coefficient_compute_quarter_moon) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 21; /* ~15 jours après le 6 janvier */

    /* When */
    int coeff = coefficient_compute(&d);

    /* Then */
    ASSERT_INT_EQ(1, coeff >= 20 && coeff <= 30);
}
