/*
 * test_html_report.c
 * Rôle : tests unitaires du module html_report (génération réussie,
 *        arguments NULL, contenu du rapport, chemin invalide).
 */

#include "date.h"
#include "html_report.h"
#include "location.h"
#include "support/test.h"
#include "tide.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Vérifie la génération réussie d'un rapport HTML non vide pour Brest. */
TEST(test_html_report_generate_success) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Brest");
    TideTimes tides;
    tide_compute(&d, loc, &tides);
    const char* path = "/tmp/tides_html_test.html";

    /* When */
    int rc = html_report_generate(&d, loc, &tides, path);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(0, rc);
}

/* Vérifie le retour d'erreur (-1) pour un argument date NULL. */
TEST(test_html_report_generate_null_date) {
    /* Given */
    const Location* loc = location_find_by_name("Brest");
    TideTimes tides;
    memset(&tides, 0, sizeof(tides));

    /* When */
    int rc = html_report_generate(NULL, loc, &tides, "/tmp/tides_html_null_date.html");

    /* Then */
    ASSERT_INT_EQ(-1, rc);
}

/* Vérifie le retour d'erreur (-1) pour un argument tides NULL. */
TEST(test_html_report_generate_null_tides) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Brest");

    /* When */
    int rc = html_report_generate(&d, loc, NULL, "/tmp/tides_html_null_tides.html");

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(-1, rc);
}

/* Vérifie le retour d'erreur (-1) pour un argument path NULL. */
TEST(test_html_report_generate_null_path) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Brest");
    TideTimes tides;
    tide_compute(&d, loc, &tides);

    /* When */
    int rc = html_report_generate(&d, loc, &tides, NULL);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(-1, rc);
}

/* Vérifie que le HTML généré contient la date, le lieu, les données de sortie et le graphique. */
TEST(test_html_report_generate_contains_input_data) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Marseille");
    TideTimes tides;
    tide_compute(&d, loc, &tides);
    const char* path = "/tmp/tides_html_contains.html";

    /* When */
    int generate_rc = html_report_generate(&d, loc, &tides, path);
    FILE* f = fopen(path, "r");
    int file_is_null = (f == NULL) ? 1 : 0;
    char* buf = NULL;
    if (f != NULL) {
        long size = 0;
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        if (size > 0) {
            fseek(f, 0, SEEK_SET);
            buf = malloc((size_t)size + 1); /* NOLINT(clang-analyzer-unix.Errno) */
            if (buf != NULL) {
                fread(buf, 1, (size_t)size, f);
                buf[size] = '\0'; /* NOLINT(clang-analyzer-security.ArrayBound) */
            }
        }
        fclose(f);
    }

    /* Then */
    int check_failed = 0;
    if (buf != NULL) {
        if (strstr(buf, "2024-01-15") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marseille") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée haute 1") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée basse 1") == NULL)
            check_failed = 1;
        if (strstr(buf, "tideChart") == NULL)
            check_failed = 1;
        if (strstr(buf, "chart.js") == NULL)
            check_failed = 1;
    }
    free(buf);

    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(0, generate_rc);
    ASSERT_INT_EQ(0, file_is_null);
    ASSERT_INT_EQ(0, check_failed);
}

/* Vérifie le retour d'erreur (-1) pour un chemin de répertoire inexistant. */
TEST(test_html_report_generate_invalid_path) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Brest");
    TideTimes tides;
    tide_compute(&d, loc, &tides);

    /* When */
    int rc = html_report_generate(&d, loc, &tides, "/tmp/nonexistent_dir/out.html");

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(-1, rc);
}
