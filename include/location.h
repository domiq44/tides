/*
 * location.h
 * Rôle : définition de la structure Location (station de marée avec
 *        nom, coordonnées et intervalle lunitidal par défaut), recherche
 *        par nom, par coordonnées, et chargement de configuration externe
 *        (~/.tidesrc ou variable TIDES_CONFIG).
 */

#ifndef LOCATION_H
#define LOCATION_H

typedef struct {
    const char* name;
    double latitude;
    double longitude;
    double default_lunitidal_interval_hours;
} Location;

const Location* location_default(void);
const Location* location_find_by_name(const char* name);
const Location* location_from_coordinates(double latitude, double longitude);

/* Charge un fichier de configuration de stations.
   Format attendu : une ligne par station, "nom,intervalle_lunitidal_en_heures".
   Les lignes vides et commençant par # sont ignorées.
   Retourne 0 en cas de succès, -1 sinon. */
int location_load_config(const char* path);

/* Charge depuis la variable d'environnement TIDES_CONFIG, ou ~/.tidesrc par défaut. */
int location_load_config_from_env(void);

/* Libère la mémoire allouée par le chargement de configuration. */
void location_cleanup_config(void);

extern const Location locations[];

#endif
