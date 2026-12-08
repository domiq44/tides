# Utilisation

⚠️  **AVERTISSEMENT IMPORTANT** : ce programme utilise un modèle
d'équilibre statique simplifié. Les heures de marée affichées peuvent
présenter des écarts de plusieurs heures par rapport à la réalité.
**Ne pas utiliser pour la navigation.** Consultez les tables officielles
(SHOM pour la France, NOAA pour les États-Unis, BODC pour le
Royaume-Uni).

## Compilation

Avec Make :

```bash
make
```

Avec CMake :

```bash
cmake -S . -B build && cmake --build build
```

L'exécutable se trouve dans `build/tides`.

## Lancement

```bash
./build/tides YYYY-MM-DD [lieu | intervalle_lunitidal_en_heures]
```

- `YYYY-MM-DD` : date pour laquelle calculer les marées (obligatoire).
- `lieu` : station de marée (Brest, Cherbourg, Le Havre, Marseille, etc. - voir la liste complète ci-dessous).
- `intervalle_lunitidal_en_heures` : heures entre le transit lunaire et la
  marée haute (optionnel, défaut : celui du lieu).

## Stations de marée supportées

Le programme inclut 24 stations françaises par défaut avec leur intervalle
lunitidal :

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

## Personnalisation des stations (fichier de configuration)

Vous pouvez ajouter ou surcharger des stations via un fichier de
configuration. Le programme le cherche dans cet ordre :

1. La variable d'environnement `TIDES_CONFIG` (chemin vers un fichier).
2. Le fichier `~/.tidesrc` (répertoire personnel).

Format du fichier (une station par ligne) :

```text
# Commentaire
nom_de_la_station,intervalle_lunitidal_en_heures
```

Exemple `~/.tidesrc` :

```text
# Mes stations personnelles
MonPort,3.5
AutrePort,7.0
```

Les stations définies dans le fichier de configuration ont priorité sur
les stations intégrées en cas de nom identique. Les stations intégrées
non surchargées restent disponibles.

Le fichier de configuration est optionnel : le programme fonctionne
normalement sans lui, en utilisant uniquement les stations intégrées.

## Exemples

```bash
./build/tides 2024-01-15 Brest
./build/tides 2024-01-15 Marseille
./build/tides 2024-01-15 2.5
```

## Sortie

```text
Date: 2024-01-15
Lieu: Brest
Lunitidal interval: 2.50 h
High tide 1: 14:30
Low tide 1:  20:42
High tide 2: 02:55
Low tide 2:  09:07
Coefficient de marée: 83

AVERTISSEMENT: modèle d'équilibre statique simplifié.
  Erreur pouvant atteindre plusieurs heures selon le lieu et la date.
  NE PAS utiliser pour la navigation. Consultez les tables officielles
  (SHOM pour la France, NOAA pour les États-Unis, etc.).
```

⚠️  Les heures sont approximatives et exprimées en heure locale. Ce modèle
simplifié ne remplace pas les tables officielles pour la navigation.

## Évaluation de la précision

L'outil `tides_eval` compare les calculs du programme avec des données de
référence externes (une ligne par relevé, plusieurs dates/localisations
supportées).

### Compilation de tides_eval

```bash
make eval
```

### Lancement de tides_eval

```bash
./build/tides_eval <fichier_references.csv> [rapport_sortie.csv]
```

- `fichier_references.csv` : données de référence (obligatoire).
- `rapport_sortie.csv` : rapport détaillé en sortie (optionnel).

### Format du fichier de référence

```text
date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle
```

- `date` : YYYY-MM-DD.
- `nom_lieu` : Brest, Cherbourg, Le Havre ou Marseille.
- `heure_mh1_reelle` : première marée haute réelle (HHMM), vide si inconnue.
- `heure_bm1_reelle` : première marée basse réelle (HHMM), vide si inconnue.

Exemple :

```text
date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle
2024-01-15,Brest,0815,1430
2024-01-16,Marseille,0600,1215
```

Le rapport affiche, pour chaque entrée, l'heure calculée, l'heure de
référence, l'écart en minutes, puis une synthèse (écart moyen et max).

Les données de référence doivent provenir d'une source fiable (SHOM pour
la France, NOAA pour les États-Unis, etc.). Le fichier
`data/reference_tides.csv` contient des données réelles issues du SHOM
pour le port de Brest (décembre 2026), cohérentes avec le rapport
d'évaluation de `docs/EVALUATION.md`.
