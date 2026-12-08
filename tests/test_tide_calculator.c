/*
 * test_tide_calculator.c
 * Rôle : tests unitaires du module tide_calculator (rejet sans arguments,
 *        rejet date invalide, acceptation date seule, avec lieu, avec
 *        intervalle numérique).
 */

#include "test.h"
#include "tide_calculator.h"

/* Vérifie qu'aucun argument rejette la demande (code de retour 1). */
TEST(test_calculator_rejects_no_args) {
    /* Given */
    char* argv[] = {"tides"};
    int argc = 1;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(1, rc);
}

/* Vérifie qu'une date invalide est rejetée (code de retour 1). */
TEST(test_calculator_rejects_invalid_date) {
    /* Given */
    char* argv[] = {"tides", "not-a-date"};
    int argc = 2;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(1, rc);
}

/* Vérifie l'acceptation d'une date valide sans lieu ni intervalle. */
TEST(test_calculator_accepts_valid_date) {
    /* Given */
    char* argv[] = {"tides", "1970-01-01"};
    int argc = 2;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(0, rc);
}

/* Vérifie l'acceptation d'une date valide avec le lieu Brest. */
TEST(test_calculator_accepts_valid_date_with_location) {
    /* Given */
    char* argv[] = {"tides", "1970-01-01", "Brest"};
    int argc = 3;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(0, rc);
}

/* Vérifie l'acceptation d'une date valide avec le lieu Marseille. */
TEST(test_calculator_accepts_valid_date_with_marseille) {
    /* Given */
    char* argv[] = {"tides", "1970-01-01", "Marseille"};
    int argc = 3;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(0, rc);
}

/* Vérifie l'acceptation d'une date valide avec un intervalle lunitidal numérique. */
TEST(test_calculator_accepts_valid_date_with_interval) {
    /* Given */
    char* argv[] = {"tides", "1970-01-01", "2.5"};
    int argc = 3;

    /* When */
    int rc = tide_calculator_run(argc, argv);

    /* Then */
    ASSERT_INT_EQ(0, rc);
}
