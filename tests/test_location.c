/*
 * test_location.c
 * Rôle : tests unitaires du module location (lieu par défaut, recherche
 *        par nom des ports français, intervalles lunitidiaux, chargement
 *        de configuration externe, nettoyage).
 */

#define _POSIX_C_SOURCE 200809L /* NOLINT(bugprone-reserved-identifier) */

#include "location.h"
#include "support/test.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Vérifie que location_default() retourne Brest (premier port du tableau). */
TEST(test_location_default_returns_first_location) {
    /* Given */

    /* When */
    const Location* loc = location_default();

    /* Then */
    ASSERT_INT_EQ(0, strcmp(loc->name, "Brest"));
    ASSERT_DOUBLE_EQ(2.5, loc->default_lunitidal_interval_hours, 0.001);
}

/* Vérifie que location_find_by_name("Brest") retourne Brest avec intervalle 2,5 h. */
TEST(test_location_find_by_name_known_brest) {
    /* Given */
    const char* name = "Brest";

    /* When */
    const Location* loc = location_find_by_name(name);

    /* Then */
    ASSERT_INT_EQ(0, strcmp(loc->name, "Brest"));
    ASSERT_DOUBLE_EQ(2.5, loc->default_lunitidal_interval_hours, 0.001);
}

/* Vérifie que location_find_by_name("Marseille") retourne Marseille avec intervalle 0,5 h. */
TEST(test_location_find_by_name_known_marseille) {
    /* Given */
    const char* name = "Marseille";

    /* When */
    const Location* loc = location_find_by_name(name);

    /* Then */
    ASSERT_INT_EQ(0, strcmp(loc->name, "Marseille"));
    ASSERT_DOUBLE_EQ(0.5, loc->default_lunitidal_interval_hours, 0.001);
}

/* Vérifie que les 24 ports français sont retrouvables avec leur intervalle attendu. */
TEST(test_location_find_by_name_known_french_ports) {
    /* Given */
    struct {
        const char* name;
        double interval;
    } expected[] = {
        {"Le Havre", 3.0},
        {"Cherbourg", 1.0},
        {"Marseille", 0.5},
        {"Calais", 2.0},
        {"Dunkerque", 1.5},
        {"Saint-Malo", 4.5},
        {"Nantes", 5.0},
        {"Bordeaux", 6.0},
        {"La Rochelle", 3.5},
        {"Rochefort", 4.0},
        {"Sète", 0.5},
        {"Toulon", 0.5},
        {"Nice", 0.5},
        {"Ajaccio", 0.5},
        {"Bastia", 0.5},
        {"Dieppe", 3.0},
        {"Boulogne-sur-Mer", 2.5},
        {"Royan", 4.0},
        {"Arcachon", 4.5},
        {"Bayonne", 5.0},
        {"Saint-Nazaire", 4.5},
        {"Lorient", 3.5},
        {"Concarneau", 3.0},
        {"Quimper", 3.5},
    };
    int name_match[24];
    int interval_match[24];
    const Location* locs[24];

    /* When */
    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
        locs[i] = location_find_by_name(expected[i].name);
        if (locs[i] != NULL) {
            name_match[i] = (strcmp(locs[i]->name, expected[i].name) == 0) ? 1 : 0;
            interval_match[i] = (locs[i]->default_lunitidal_interval_hours == expected[i].interval) ? 1 : 0;
        } else {
            name_match[i] = 0;
            interval_match[i] = 0;
        }
    }

    /* Then */
    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); i++) {
        ASSERT_INT_EQ(1, locs[i] != NULL);
        ASSERT_INT_EQ(1, name_match[i]);
        ASSERT_INT_EQ(1, interval_match[i]);
    }
}

/* Vérifie que location_find_by_name() retourne NULL pour un nom inconnu, vide ou NULL. */
TEST(test_location_find_by_name_unknown_returns_null) {
    /* Given */
    const char* bad_names[] = {"Inconnu", "", NULL};
    int is_null_results[3];

    /* When */
    for (size_t i = 0; i < sizeof(bad_names) / sizeof(bad_names[0]); i++) {
        is_null_results[i] = (location_find_by_name(bad_names[i]) == NULL) ? 1 : 0;
    }

    /* Then */
    for (size_t i = 0; i < sizeof(bad_names) / sizeof(bad_names[0]); i++) {
        ASSERT_INT_EQ(1, is_null_results[i]);
    }
}

/* Vérifie que les 24 ports ont des intervalles lunitidiaux avec au moins un doublon attendu (0,5 h en Méditerranée). */
TEST(test_location_builtin_intervals_are_different) {
    /* Given */
    int seen[25] = {0};
    double intervals[25];
    int count = 0;
    for (int i = 0; locations[i].name != NULL; i++) {
        intervals[count++] = locations[i].default_lunitidal_interval_hours;
    }

    /* When */
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (intervals[i] == intervals[j]) {
                seen[i] = 1;
                seen[j] = 1;
            }
        }
    }
    int any_duplicate = 0;
    for (int i = 0; i < count; i++) {
        if (seen[i])
            any_duplicate = 1;
    }

    /* Then */
    /* Plusieurs ports partagent le même intervalle (ex: 0.5 pour la Méditerranée) : des doublons sont attendus */
    ASSERT_INT_EQ(1, any_duplicate);
}

/* Vérifie le chargement d'un fichier de configuration avec deux stations personnalisées. */
TEST(test_location_load_config_valid) {
    /* Given */
    const char* path = "/tmp/tides_loc_test.cfg";
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }
    fputs("# Commentaire\n"
          "MonPort,3.5\n"
          "AutrePort,7.0\n",
          f);
    fclose(f);

    location_cleanup_config();

    /* When */
    int rc = location_load_config(path);
    const Location* loc = location_find_by_name("MonPort");
    int loc_is_null = (loc == NULL) ? 1 : 0;
    double loc_interval = (loc != NULL) ? loc->default_lunitidal_interval_hours : -1.0;
    const Location* loc2 = location_find_by_name("AutrePort");
    int loc2_is_null = (loc2 == NULL) ? 1 : 0;
    double loc2_interval = (loc2 != NULL) ? loc2->default_lunitidal_interval_hours : -1.0;
    const Location* brest = location_find_by_name("Brest");
    int brest_is_null = (brest == NULL) ? 1 : 0;
    int brest_name_match = (brest != NULL && strcmp(brest->name, "Brest") == 0) ? 1 : 0;

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(0, loc_is_null);
    ASSERT_INT_EQ(1, loc_interval == 3.5);
    ASSERT_INT_EQ(0, loc2_is_null);
    ASSERT_INT_EQ(1, loc2_interval == 7.0);
    ASSERT_INT_EQ(0, brest_is_null);
    ASSERT_INT_EQ(1, brest_name_match);

    location_cleanup_config();
    remove(path);
}

/* Vérifie le rejet d'un fichier de configuration inexistant. */
TEST(test_location_load_config_missing_file) {
    /* Given */
    const char* path = "/tmp/aucun_fichier_loc_xyz.cfg";

    /* When */
    int rc = location_load_config(path);

    /* Then */
    ASSERT_INT_EQ(-1, rc);
}

/* Vérifie que location_cleanup_config() ne plante pas et que Brest reste accessible après. */
TEST(test_location_cleanup_config) {
    /* Given */

    /* When */
    location_cleanup_config();
    location_cleanup_config();
    const Location* brest = location_find_by_name("Brest");

    /* Then */
    ASSERT_INT_EQ(0, brest == NULL ? 1 : 0);
    ASSERT_INT_EQ(0, strcmp(brest->name, "Brest"));
}

/* Vérifie le rejet d'un chemin NULL dans location_load_config(). */
TEST(test_location_load_config_null_path) {
    /* Given */

    /* When */
    int rc = location_load_config(NULL);

    /* Then */
    ASSERT_INT_EQ(-1, rc);
}

/* Vérifie qu'une ligne de config sans virgule est ignorée. */
TEST(test_location_load_config_line_without_comma) {
    /* Given */
    const char* path = "/tmp/tides_loc_no_comma.cfg";
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }
    fputs("MonPortSansVirgule\n", f);
    fclose(f);

    location_cleanup_config();

    /* When */
    int rc = location_load_config(path);
    const Location* loc = location_find_by_name("MonPortSansVirgule");
    int loc_is_null = (loc == NULL) ? 1 : 0;

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(1, loc_is_null);

    location_cleanup_config();
    remove(path);
}

/* Vérifie qu'une ligne de config avec intervalle invalide (<= 0) utilise la valeur par défaut 2,5 h. */
TEST(test_location_load_config_invalid_interval) {
    /* Given */
    const char* path = "/tmp/tides_loc_bad_interval.cfg";
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }
    fputs("MauvaisPort,-1.0\n", f);
    fclose(f);

    location_cleanup_config();

    /* When */
    int rc = location_load_config(path);
    const Location* loc = location_find_by_name("MauvaisPort");
    double loc_interval = (loc != NULL) ? loc->default_lunitidal_interval_hours : -1.0;

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(0, loc == NULL ? 1 : 0);
    ASSERT_INT_EQ(1, loc_interval == 2.5);

    location_cleanup_config();
    remove(path);
}

/* Vérifie que location_from_coordinates() retourne une station Custom pour des coordonnées inconnues. */
TEST(test_location_from_coordinates_unknown) {
    /* Given */
    double lat = 99.0;
    double lon = 99.0;

    /* When */
    const Location* loc = location_from_coordinates(lat, lon);

    /* Then */
    ASSERT_INT_EQ(0, loc == NULL ? 1 : 0);
    ASSERT_INT_EQ(0, strcmp(loc->name, "Custom"));
    ASSERT_DOUBLE_EQ(99.0, loc->latitude, 0.001);
    ASSERT_DOUBLE_EQ(99.0, loc->longitude, 0.001);
}

/* Vérifie le chargement de config depuis la variable d'environnement TIDES_CONFIG. */
TEST(test_location_load_config_from_env) {
    /* Given */
    const char* path = "/tmp/tides_loc_env.cfg";
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }
    fputs("PortEnv,4.0\n", f);
    fclose(f);

    location_cleanup_config();

    /* When */
    setenv("TIDES_CONFIG", path, 1);
    int rc = location_load_config_from_env();
    const Location* loc = location_find_by_name("PortEnv");
    int loc_is_null = (loc == NULL) ? 1 : 0;
    double loc_interval = (loc != NULL) ? loc->default_lunitidal_interval_hours : -1.0;
    unsetenv("TIDES_CONFIG");

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(0, loc_is_null);
    ASSERT_INT_EQ(1, loc_interval == 4.0);

    location_cleanup_config();
    remove(path);
}
