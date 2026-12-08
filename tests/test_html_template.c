/*
 * test_html_template.c
 * Rôle : tests unitaires du module html_template (rendu HTML, arguments
 *        NULL, contenu du rapport).
 */

#include "date.h"
#include "html_template.h"
#include "location.h"
#include "support/test.h"
#include "tide.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Génère les données de marée pour une date et un lieu donnés. */
static int build_tide_data(const Date* date, const Location* loc, TideTimes* out, char* data_js, size_t data_js_size) {
    tide_compute(date, loc, out);

    int h1 = out->high_tide_1.hour * 60 + out->high_tide_1.minute;
    int b1 = out->low_tide_1.hour * 60 + out->low_tide_1.minute;
    int h2 = out->high_tide_2.hour * 60 + out->high_tide_2.minute;
    int b2 = out->low_tide_2.hour * 60 + out->low_tide_2.minute;

    int evt_min[4] = {h1, b1, h2, b2};
    int evt_height[4] = {1, 0, 1, 0};

    /* Tri simple par heure croissante */
    sort_int_pairs(evt_min, evt_height, 4);

    /* Générer le JSON des données du graphique (48 points, toutes les 30 min) */
    return tide_data_js(evt_min, evt_height, 4, data_js, data_js_size);
}

/* Vérifie que html_template_render génère un fichier HTML valide. */
TEST(test_html_template_render_success) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Brest");
    TideTimes tides;
    char data_js[8192];
    int build_rc = build_tide_data(&d, loc, &tides, data_js, sizeof(data_js));

    HtmlTemplateData tmpl = {
        .date = &d,
        .location = loc,
        .tides = &tides,
        .data_js = data_js,
        .mh1_minutes = 527,
        .bm1_minutes = 155,
        .mh2_minutes = 1222,
        .bm2_minutes = 848,
    };
    const char* path = "/tmp/tides_html_template_test.html";

    /* When */
    int rc = html_template_render(&tmpl, path);

    /* Then */
    int check_failed = 0;

    /* Lire le fichier généré */
    FILE* f = fopen(path, "r");
    int file_ok = (f != NULL);
    char* buf = NULL;
    if (file_ok) {
        long size = 0;
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET); /* NOLINT(bugprone-unsafe-functions) */
        if (size > 0) {
            buf = malloc((size_t)size + 1); /* NOLINT(clang-analyzer-unix.Errno) */
            if (buf != NULL) {
                fread(buf, 1, (size_t)size, f);
                buf[size] = '\0'; /* NOLINT(clang-analyzer-security.ArrayBound) */
            }
        }
        fclose(f);
    }

    /* Vérifier le contenu du fichier (sans ASSERT pour éviter les fuites) */
    if (buf != NULL) {
        if (strstr(buf, "<!doctype html>") == NULL)
            check_failed = 1;
        if (strstr(buf, "2024-01-15") == NULL)
            check_failed = 1;
        if (strstr(buf, "Brest") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée haute 1") == NULL)
            check_failed = 1;
        if (strstr(buf, "tideChart") == NULL)
            check_failed = 1;
        if (strstr(buf, "chart.js") == NULL)
            check_failed = 1;
        if (strstr(buf, "⚠️") == NULL)
            check_failed = 1;
    }
    free(buf);
    remove(path);

    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, build_rc >= 0);
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(1, file_ok);
    ASSERT_INT_EQ(0, check_failed);
}

/* Vérifie le rejet des arguments NULL. */
TEST(test_html_template_render_null_args) {
    /* Given */

    /* When */
    int rc1 = html_template_render(NULL, "/tmp/tides_html_template_null.html");
    int rc2 = html_template_render(&(HtmlTemplateData){0}, NULL);

    /* Then */
    ASSERT_INT_EQ(-1, rc1);
    ASSERT_INT_EQ(-1, rc2);
}

/* Vérifie que le HTML généré contient toutes les données attendues. */
TEST(test_html_template_render_contains_data) {
    /* Given */
    Date d;
    int parse_rc = date_parse("2024-01-15", &d);
    const Location* loc = location_find_by_name("Marseille");
    TideTimes tides;
    char data_js[8192];
    int build_rc = build_tide_data(&d, loc, &tides, data_js, sizeof(data_js));

    HtmlTemplateData tmpl = {
        .date = &d,
        .location = loc,
        .tides = &tides,
        .data_js = data_js,
        .mh1_minutes = 527,
        .bm1_minutes = 155,
        .mh2_minutes = 1222,
        .bm2_minutes = 848,
    };
    const char* path = "/tmp/tides_html_template_contains.html";

    /* When */
    int rc = html_template_render(&tmpl, path);

    /* Then */
    int check_failed = 0;

    FILE* f = fopen(path, "r");
    int file_ok = (f != NULL);
    char* buf = NULL;
    if (file_ok) {
        long size = 0;
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET); /* NOLINT(bugprone-unsafe-functions) */
        if (size > 0) {
            buf = malloc((size_t)size + 1); /* NOLINT(clang-analyzer-unix.Errno) */
            if (buf != NULL) {
                fread(buf, 1, (size_t)size, f);
                buf[size] = '\0'; /* NOLINT(clang-analyzer-security.ArrayBound) */
            }
        }
        fclose(f);
    }

    /* Vérifier le contenu du fichier (sans ASSERT pour éviter les fuites) */
    if (buf != NULL) {
        if (strstr(buf, "<!doctype html>") == NULL)
            check_failed = 1;
        if (strstr(buf, "2024-01-15") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marseille") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée haute 1") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée basse 1") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée haute 2") == NULL)
            check_failed = 1;
        if (strstr(buf, "Marée basse 2") == NULL)
            check_failed = 1;
        if (strstr(buf, "Coefficient de marée") == NULL)
            check_failed = 1;
        if (strstr(buf, "tideChart") == NULL)
            check_failed = 1;
        if (strstr(buf, "chart.js") == NULL)
            check_failed = 1;
        if (strstr(buf, "⚠️") == NULL)
            check_failed = 1;
        if (strstr(buf, "SHOM") == NULL)
            check_failed = 1;
        if (strstr(buf, "NOAA") == NULL)
            check_failed = 1;
        if (strstr(buf, "BODC") == NULL)
            check_failed = 1;
    }
    free(buf);
    remove(path);

    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, build_rc >= 0);
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(1, file_ok);
    ASSERT_INT_EQ(0, check_failed);
}
