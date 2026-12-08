# Location - Stations de marée

Le module `location` définit une station de marée par son nom, ses
coordonnées et son intervalle lunitidal par défaut. Cet intervalle est le
décalage, en heures, entre le transit lunaire et la marée haute pour ce
lieu.

## Structure

```c
typedef struct {
    const char *name;
    double latitude;
    double longitude;
    double default_lunitidal_interval_hours;
} Location;
```

## Stations supportées (24 ports français)

| Nom | Intervalle lunitidal par défaut |
| --- | --- |
| Brest | 2.5 h |
| Le Havre | 3.0 h |
| Cherbourg | 1.0 h |
| Marseille | 0.5 h |
| Calais | 2.0 h |
| Dunkerque | 1.5 h |
| Saint-Malo | 4.5 h |
| Nantes | 5.0 h |
| Bordeaux | 6.0 h |
| La Rochelle | 3.5 h |
| Rochefort | 4.0 h |
| Sète | 0.5 h |
| Toulon | 0.5 h |
| Nice | 0.5 h |
| Ajaccio | 0.5 h |
| Bastia | 0.5 h |
| Dieppe | 3.0 h |
| Boulogne-sur-Mer | 2.5 h |
| Royan | 4.0 h |
| Arcachon | 4.5 h |
| Bayonne | 5.0 h |
| Saint-Nazaire | 4.5 h |
| Lorient | 3.5 h |
| Concarneau | 3.0 h |
| Quimper | 3.5 h |

## Fonctions

- `location_default(void)` : retourne le lieu par défaut (Brest).
- `location_find_by_name(const char *name)` : recherche un lieu par nom.
  Retourne NULL si le nom est inconnu ou NULL.
- `location_from_coordinates(double latitude, double longitude)` :
  retourne une station "Custom" si aucune station ne correspond exactement
  aux coordonnées données.
- `location_load_config(const char *path)` : charge des stations
  supplémentaires depuis un fichier de configuration (format :
  `nom,intervalle_lunitidal_en_heures`, une par ligne).
- `location_load_config_from_env(void)` : charge depuis la variable
  d'environnement `TIDES_CONFIG` ou le fichier `~/.tidesrc` par défaut.
- `location_cleanup_config(void)` : libère la mémoire allouée par le
  chargement de configuration.

## Personnalisation des stations

Les stations définies dans le fichier de configuration (`~/.tidesrc` ou
variable `TIDES_CONFIG`) ont priorité sur les stations intégrées en cas de
nom identique. Les stations intégrées non surchargées restent disponibles.

Le fichier de configuration est optionnel : le programme fonctionne
normalement sans lui, en utilisant uniquement les stations intégrées.

## Utilisation

Le module `tide` utilise l'intervalle lunitidal du `Location` passé en
paramètre pour calculer les heures de marée. Si NULL est passé, le lieu
par défaut est utilisé.
