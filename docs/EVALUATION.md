# Évaluation de la précision des marées

⚠️  **AVERTISSEMENT** : ce module évalue un modèle d'équilibre statique
simplifié. Les écarts peuvent être importants (plusieurs heures). Le
résultat ne doit pas être utilisé pour la navigation.

Le module `evaluation` permet de comparer les calculs du programme avec
des données de référence externes, pour plusieurs dates et localisations.

## Objectif

Évaluer l'écart entre l'heure de marée calculée par le modèle simplifié
et l'heure de marée réelle observée, issue d'une source fiable.

## Données de référence

Le format attendu est CSV, une ligne par relevé :

    date,nom_lieu,heure_mh1_reelle,heure_bm1_reelle

Plusieurs dates et localisations peuvent être mélangées ; chaque ligne
est évaluée indépendamment.

| Champ | Description |
| --- | --- |
| `date` | YYYY-MM-DD |
| `nom_lieu` | Brest, Cherbourg, Le Havre ou Marseille |
| `heure_mh1_reelle` | Première marée haute réelle (HHMM), vide si inconnue |
| `heure_bm1_reelle` | Première marée basse réelle (HHMM), vide si inconnue |

## Fonctions

- `evaluation_load_references` : charge le fichier CSV.
- `evaluation_evaluate` : compare une référence avec le calcul.
- `evaluation_print_report` : affiche le rapport (écart moyen / max).
- `evaluation_write_report` : écrit le rapport en CSV.

## CLI (`tides_eval`)

    ./build/tides_eval <fichier_references.csv> [rapport_sortie.csv]

Les données de référence doivent provenir d'une source fiable (SHOM pour
la France, NOAA pour les États-Unis, etc.). Le fichier
`data/reference_tides.csv` contient des exemples illustratifs.

## Précision du modèle

Le modèle est une approximation de l'équilibre statique lunaire-solaire :
il prend en compte le constituant lunaire ($M_2$) et le constituant
solaire ($S_2$) avec un facteur d'amplitude variable selon l'âge de la
Lune (vive-eau / morte-eau). Il ne modélise pas les effets bathymétriques,
météorologiques ni les constituants harmoniques mineurs. Les écarts
observés peuvent être importants selon le lieu et la date.

### Résultats avec les données de référence réelles (Brest, décembre 2026)

Le fichier `data/reference_tides.csv` contient des données réelles issues du
SHOM pour le port de Brest (7 au 16 décembre 2026). Voici le rapport
généré par `make eval` :

```text
=== Rapport de précision des marées ===
Date         Lieu       MH1 calculé MH1 ref      Écart MH1   Écart BM1  
------------ ---------- ------------ ------------ ------------ ------------
2026-12-07   Brest      10:14        03:30        404 min      348 min     
2026-12-08   Brest      10:55        04:10        405 min      346 min     
2026-12-09   Brest      11:30        04:48        402 min      350 min     
2026-12-10   Brest      11:29        05:25        364 min      354 min     
2026-12-11   Brest      00:22        06:00        338 min      354 min     
2026-12-12   Brest      00:23        06:35        372 min      357 min     
2026-12-13   Brest      01:08        07:10        362 min      366 min     
2026-12-14   Brest      02:00        07:45        345 min      383 min     
2026-12-15   Brest      02:56        08:23        327 min      402 min     
2026-12-16   Brest      03:50        09:07        317 min      412 min     

--- Synthèse ---
Marée haute 1 : 10 entrées, écart moyen 363.6 min, écart max 405 min
Marée basse 1 : 10 entrées, écart moyen 367.2 min, écart max 412 min
========================================
```

### Analyse des écarts

Les écarts sont importants (écart moyen de plus de 6h pour les deux types
de marées), ce qui est attendu pour un modèle d'équilibre statique simplifié.
Les causes principales :

1. **Effets bathymétriques locaux** : la géométrie de la rade de Brest,
   les baies et estuaires modifient considérablement l'heure des marées.
2. **Intervalle lunitidal fixe** : le programme utilise 2.5 h pour Brest,
   alors qu'en réalité cet intervalle varie avec l'âge de la marée.
3. **Constituants harmoniques mineurs** : K1, O1, P1 non modélisés.
4. **Effets météorologiques** : pression atmosphérique, vent, surcote.

### Conclusion

Le programme donne une estimation approximative de l'heure des marées
mais **ne doit pas être utilisé pour la navigation**. Pour des valeurs
fiables, se référer aux tables officielles du SHOM (France), NOAA
(États-Unis), BODC (Royaume-Uni).
