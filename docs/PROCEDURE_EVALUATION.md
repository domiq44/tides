# Procedure pratique : evaluer la precision pour une date et un lieu donnes

Ce document decrit, etape par etape, la demarche pour evaluer la precision
du programme sur une localisation et une date particulieres, ou sur un jeu
de releves multiples.

## Prerequis

- Le projet est compile : `make` (produit `build/tides`) et
  `make eval` (produit `build/tides_eval`).
- Vous disposez de donnees de marées reelles pour la date et le lieu
  vises, issues d'une source fiable (SHOM pour la France, NOAA pour les
  Etats-Unis, BODC pour le Royaume-Uni, etc.).
- Vous connaissez le nom de la station de marée supportee par le
  programme, ou vous etes pret a en ajouter une.

## Stations de marée deja supportees

| Nom | Intervalle lunitidal par defaut |
| --- | --- |
| Brest | 2.5 h |
| Cherbourg | 1.0 h |
| Le Havre | 3.0 h |
| Marseille | 0.5 h |

Si votre lieu n'est pas dans cette liste, voir l'etape 3.

## Etape 1 - Recuperer des donnees de reference

Recuperer, pour chaque date et lieu a evaluer :

- la date au format `YYYY-MM-DD`,
- le nom de la station de marée,
- l'heure de la premiere marée haute reelle (HHMM),
- l'heure de la premiere marée basse reelle (HHMM).

Les heures doivent etre l'heure locale de la station.

Exemple de source : tables de marées officielles (SHOM, NOAA).

## Etape 2 - Preparer le fichier CSV de references

Creer un fichier texte avec une ligne par relevé. Format :

```text
date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle
```

- `date` : `YYYY-MM-DD`
- `nom_lieu` : exactement l'un des noms supportes (voir etape 1)
- `heure_mh1_reelle` : `HHMM`, vide si inconnue
- `heure_bm1_reelle` : `HHMM`, vide si inconnue

Exemple pour deux dates et deux lieux :

```text
date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle
2024-01-15,Brest,0815,1430
2024-02-20,Marseille,0545,1200
2024-06-21,Cherbourg,1115,1730
```

Plusieurs dates et localisations peuvent etre melangees ; chaque ligne est
evaluee indépendamment.

## Etape 3 - Ajouter une nouvelle localisation (si necessaire)

Si le lieu visé n'est pas supporte :

1. Ouvrir `src/location.c`.
2. Ajouter une entree dans le tableau `builtin_locations` et dans le
   tableau `locations` (exemple) :

   { "NomDuLieu", intervalle_lunitidal_en_heures },

   Remplacer `intervalle_lunitidal_en_heures` par la valeur connue pour
   cette station (en heures, par exemple `2.5`).
3. Ajouter un test unitaire dans `tests/test_location.c` pour verifier
   que `location_find_by_name("NomDuLieu")` retourne l'intervalle
   attendu.
4. Recompiler : `make` et `make test`.

## Etape 4 - Compiler l'outil d'evaluation

```bash
make eval
```

L'executable se trouve dans `build/tides_eval`.

## Etape 5 - Lancer l'evaluation

```bash
./build/tides_eval <fichier_references.csv> [rapport_sortie.csv]
```

- `<fichier_references.csv>` : votre fichier de references (obligatoire).
- `<rapport_sortie.csv>` : fichier de rapport detaille en sortie
  (optionnel).

Exemple :

```bash
./build/tides_eval mes_references.csv rapport_precision.csv
```

## Etape 6 - Interpreter le rapport

Le programme affiche, pour chaque entree :

| Colonne | Signification |
| --- | --- |
| Date | Date du relevé |
| Lieu | Station de marée |
| MH1 calcule | Heure de la premiere marée haute calculee par le programme |
| MH1 ref | Heure de reference (si fournie) |
| Ecart MH1 | Ecart absolu en minutes (calcule vs reference) |
| Ecart BM1 | Ecart absolu en minutes pour la marée basse (si fournie) |

Puis une synthèse :

- nombre d'entrées évaluees,
- écart moyen en minutes,
- écart maximum en minutes.

Un écart faible (quelques dizaines de minutes) indique que le modele
simplifie est proche de la realite pour ce lieu et cette date. Un écart
important (plusieurs heures) est attendu car le modele ne prend pas en
compte l'influence du Soleil, les effets meteorologiques, la bathymetrie
locale ni les variations de l'intervalle lunitidal.

## Etape 7 - Exporter le rapport (optionnel)

Si vous avez fournis `rapport_sortie.csv`, un fichier CSV est ecrit avec
toutes les colonnes detaillees. Il peut etre ouvert dans un tableur pour
analyse ou graphique.

## Exemple complet bout en bout

### 1. Recuperation des donnees

- 2024-01-15, Brest, marée haute 08:15, marée basse 14:30.
- 2024-02-20, Marseille, marée haute 05:45, marée basse 12:00.

### 2. Fichier `mes_references.csv`

```text
date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle
2024-01-15,Brest,0815,1430
2024-02-20,Marseille,0545,1200
```

### 3. Lancement

```bash
make eval
./build/tides_eval mes_references.csv rapport.csv
```

### 4. Lecture du rapport

Lecture du rapport affiche a l'ecran et consultation de `rapport.csv`
si besoin.

## Bonnes pratiques et limites

- Utilisez toujours des donnees de reference provenant d'une source
  officielle (SHOM, NOAA, etc.).
- Testez plusieurs dates et plusieurs lieux pour obtenir une image
  representative de la precision.
- Le modele est une approximation d'equilibre statique lunaire ; il ne
  remplace pas les tables officielles pour la navigation.
- Pour ajouter un lieu, n'oubliez pas d'ajouter aussi un test unitaire
  (respect de SRP : un fichier de test par module, une fonction par
  scénario).
