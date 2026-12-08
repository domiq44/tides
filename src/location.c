/*
 * location.c
 * Rôle : définition des 24 stations françaises avec coordonnées et
 *        intervalle lunitidal par défaut, recherche par nom ou par
 *        coordonnées, station par défaut (Brest), et chargement optionnel
 *        de stations supplémentaires depuis ~/.tidesrc ou TIDES_CONFIG.
 *
 * ATTENTION : Ce module n'est PAS thread-safe. La variable statique
 * `dynamic_locations` et le flag `config_loaded` sont accédés sans
 * synchronisation. L'utilisation est prévue pour un programme CLI
 * mono-thread uniquement. Pour une utilisation multi-thread, il
 * faudrait protéger ces accès par un mutex ou utiliser des variables
 * _Thread_local.
 */

#include "location.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    Location* items;
    size_t count;
    size_t capacity;
} LocationList;

static _Thread_local LocationList dynamic_locations = {NULL, 0, 0};
static _Thread_local int config_loaded = 0;

static char* xstrdup(const char* s) {
    size_t len = strlen(s) + 1;
    char* copy = (char*)malloc(len);
    if (copy != NULL) {
        memcpy(copy, s, len);
    }
    return copy;
}

const Location locations[] = {{"Brest", 48.39, -4.49, 2.5},      {"Le Havre", 49.49, 0.11, 3.0},
                              {"Cherbourg", 49.63, -1.62, 1.0},  {"Marseille", 43.30, 5.37, 0.5},
                              {"Calais", 51.00, 1.85, 2.0},      {"Dunkerque", 51.04, 2.38, 1.5},
                              {"Saint-Malo", 48.65, -2.02, 4.5}, {"Nantes", 47.22, -1.55, 5.0},
                              {"Bordeaux", 44.84, -0.58, 6.0},   {"La Rochelle", 46.16, -1.15, 3.5},
                              {"Rochefort", 45.94, -0.92, 4.0},  {"Sète", 43.40, 3.70, 0.5},
                              {"Toulon", 43.12, 5.93, 0.5},      {"Nice", 43.70, 7.27, 0.5},
                              {"Ajaccio", 41.92, 8.73, 0.5},     {"Bastia", 42.70, 9.45, 0.5},
                              {"Dieppe", 49.93, 1.08, 3.0},      {"Boulogne-sur-Mer", 50.73, 1.60, 2.5},
                              {"Royan", 45.63, -1.03, 4.0},      {"Arcachon", 44.65, -1.17, 4.5},
                              {"Bayonne", 43.49, -1.47, 5.0},    {"Saint-Nazaire", 47.27, -2.20, 4.5},
                              {"Lorient", 47.75, -3.37, 3.5},    {"Concarneau", 47.87, -3.92, 3.0},
                              {"Quimper", 48.00, -4.10, 3.5},    {NULL, 0.0, 0.0, 0.0}};

static void ensure_config_loaded(void) {
    if (!config_loaded) {
        location_load_config_from_env();
        config_loaded = 1;
    }
}

static int add_dynamic_location(const char* name, double latitude,
                                double longitude, /* NOLINT(bugprone-easily-swappable-parameters) */
                                double interval) {
    if (dynamic_locations.count == dynamic_locations.capacity) {
        size_t new_cap = dynamic_locations.capacity == 0 ? 8 : dynamic_locations.capacity * 2;
        Location* new_items = (Location*)realloc(dynamic_locations.items, new_cap * sizeof(Location));
        if (new_items == NULL) {
            return -1;
        }
        dynamic_locations.items = new_items;
        dynamic_locations.capacity = new_cap;
    }
    Location* loc = &dynamic_locations.items[dynamic_locations.count++];
    loc->name = xstrdup(name);
    if (loc->name == NULL) {
        return -1;
    }
    loc->latitude = latitude;
    loc->longitude = longitude;
    loc->default_lunitidal_interval_hours = interval;
    return 0;
}

const Location* location_default(void) {
    ensure_config_loaded();
    return &locations[0];
}

const Location* location_find_by_name(const char* name) {
    if (name == NULL) {
        return NULL;
    }
    ensure_config_loaded();
    /* Chercher d'abord dans les stations dynamiques (surcharge utilisateur) */
    for (size_t i = 0; i < dynamic_locations.count; i++) {
        if (strcmp(dynamic_locations.items[i].name, name) == 0) {
            return &dynamic_locations.items[i];
        }
    }
    /* Puis dans les stations par défaut */
    for (size_t i = 0; locations[i].name != NULL; i++) {
        if (strcmp(locations[i].name, name) == 0) {
            return &locations[i];
        }
    }
    return NULL;
}

const Location* location_from_coordinates(double latitude, double longitude) {
    ensure_config_loaded();
    /* Chercher une correspondance exacte dans les stations dynamiques */
    for (size_t i = 0; i < dynamic_locations.count; i++) {
        if (dynamic_locations.items[i].latitude == latitude && dynamic_locations.items[i].longitude == longitude) {
            return &dynamic_locations.items[i];
        }
    }
    /* Puis dans les stations par défaut */
    for (size_t i = 0; locations[i].name != NULL; i++) {
        if (locations[i].latitude == latitude && locations[i].longitude == longitude) {
            return &locations[i];
        }
    }
    /* Sinon retourner une station Custom */
    static _Thread_local Location custom_location = {"Custom", 0.0, 0.0, 2.5};
    custom_location.latitude = latitude;
    custom_location.longitude = longitude;
    custom_location.name = "Custom";
    custom_location.default_lunitidal_interval_hours = 2.5;
    return &custom_location;
}

int location_load_config(const char* path) {
    if (path == NULL) {
        return -1;
    }
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        return -1;
    }
    char line[256];
    while (fgets(line, sizeof(line), f) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0 || line[0] == '#') {
            continue;
        }
        /* Trouver la dernière virgule pour séparer le nom (peut contenir des espaces) de l'intervalle */
        char* last_comma = strrchr(line, ',');
        if (last_comma == NULL) {
            continue;
        }
        *last_comma = '\0';
        const char* name = line;
        char* end = NULL;
        double interval = strtod(last_comma + 1, &end);
        if (end == last_comma + 1 || interval <= 0.0) {
            interval = 2.5;
        }
        if (add_dynamic_location(name, 0.0, 0.0, interval) != 0) {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    return 0;
}

int location_load_config_from_env(void) {
    const char* env_path = getenv("TIDES_CONFIG");
    if (env_path != NULL && env_path[0] != '\0') {
        return location_load_config(env_path);
    }
    /* Essayer ~/.tidesrc par défaut */
    const char* home = getenv("HOME");
    if (home != NULL) {
        char path[512];
        int n = snprintf(path, sizeof(path), "%s/.tidesrc", home);
        if (n > 0 && (size_t)n < sizeof(path)) {
            FILE* test = fopen(path, "r");
            if (test != NULL) {
                fclose(test);
                return location_load_config(path);
            }
        }
    }
    return 0;
}

void location_cleanup_config(void) {
    for (size_t i = 0; i < dynamic_locations.count; i++) {
        free((void*)dynamic_locations.items[i].name);
    }
    free(dynamic_locations.items);
    dynamic_locations.items = NULL;
    dynamic_locations.count = 0;
    dynamic_locations.capacity = 0;
    config_loaded = 0;
}
