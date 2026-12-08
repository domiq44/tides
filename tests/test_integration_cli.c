/*
 * test_integration_cli.c
 * Rôle : test d'intégration CLI de bout en bout via
 *        tide_calculator_run() (dates valides, lieux, intervalle
 *        numérique, rejets).
 */

#include "support/test.h"
#include "tide_calculator.h"

/* Teste le flux CLI de bout en bout via tide_calculator_run (dates, lieux, intervalle, rejets). */
TEST(test_integration_cli_end_to_end) {
    /* Cas 1 : date valide avec lieu par défaut */
    /* Given */
    char* argv1[] = {"tides", "2024-01-15"};
    int argc1 = 2;

    /* When */
    int rc1 = tide_calculator_run(argc1, argv1);

    /* Then */
    ASSERT_INT_EQ(0, rc1);

    /* Cas 2 : date valide avec lieu Brest */
    /* Given */
    char* argv2[] = {"tides", "2024-01-15", "Brest"};
    int argc2 = 3;

    /* When */
    int rc2 = tide_calculator_run(argc2, argv2);

    /* Then */
    ASSERT_INT_EQ(0, rc2);

    /* Cas 3 : date valide avec lieu Marseille */
    /* Given */
    char* argv3[] = {"tides", "2024-01-15", "Marseille"};
    int argc3 = 3;

    /* When */
    int rc3 = tide_calculator_run(argc3, argv3);

    /* Then */
    ASSERT_INT_EQ(0, rc3);

    /* Cas 4 : date valide avec intervalle numérique */
    /* Given */
    char* argv4[] = {"tides", "2024-01-15", "3.0"};
    int argc4 = 4;

    /* When */
    int rc4 = tide_calculator_run(argc4, argv4);

    /* Then */
    ASSERT_INT_EQ(0, rc4);

    /* Cas 5 : date invalide (2023-02-30) -> rejet */
    /* Given */
    char* argv5[] = {"tides", "2023-02-30"};
    int argc5 = 2;

    /* When */
    int rc5 = tide_calculator_run(argc5, argv5);

    /* Then */
    ASSERT_INT_EQ(1, rc5);

    /* Cas 6 : aucun argument -> rejet */
    /* Given */
    char* argv6[] = {"tides"};
    int argc6 = 1;

    /* When */
    int rc6 = tide_calculator_run(argc6, argv6);

    /* Then */
    ASSERT_INT_EQ(1, rc6);
}
