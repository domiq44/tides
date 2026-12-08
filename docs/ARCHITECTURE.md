# Architecture

Le projet applique le principe de responsabilité unique (SRP) : chaque
module a une raison de changer et une seule.

## Modules

| Module | En-tête | Source | Responsabilité |
| --- | --- | --- | --- |
| date | `include/date.h` | `src/date.c` | Parsing et validation des dates. |
| moon | `include/moon.h` | `src/moon.c` | Transit lunaire. |
| location | `include/location.h` | `src/location.c` | Station de marée + chargement config externe. |
| tide | `include/tide.h` | `src/tide.c` | Heures de marée. |
| tide_calculator | `tide_calculator.h` | `tide_calculator.c` | CLI. |
| evaluation | `include/evaluation.h` | `src/evaluation.c` | Précision. |
| evaluation_cli | include/evaluation_cli.h | src/evaluation_cli.c | CLI évaluation. |
| html_report | html_report.h | html_report.c | Préparation des données de marée + rendu HTML délégué. |
| html_template | include/html_template.h | src/html_template.c | Rendu HTML/CSS/JS du rapport. |
| html_report_cli | html_report_cli.h | html_report_cli.c | CLI HTML. |
| main | `src/main.c` | - | Point d'entrée. |

## Détails des responsabilités

- **date** : parsing, validation et calcul de jours depuis l'époque pour
  une date calendaire (YYYY-MM-DD).
- **moon** : calcul du moment du transit lunaire (culmination) pour
  un nombre de jours donné.
- **location** : définition d'une station de marée avec son nom et son
  intervalle lunitidal par défaut, plus la recherche par nom. Supporte
  le chargement de stations supplémentaires depuis un fichier de
  configuration (`~/.tidesrc` ou variable `TIDES_CONFIG`).
- **tide** : calcul des heures de marées hautes et basses à partir du
  transit lunaire et de l'intervalle lunitidal du lieu.
- **tide_calculator** : interface CLI : parsing des arguments, appel du
  calcul, affichage des résultats.
- **evaluation** : chargement de références, comparaison calcul vs
  référence, calcul des écarts, rapport de précision.
- **evaluation_cli** : interface CLI de l'outil d'évaluation.
- **html_report** : préparation des données de marée (heures, tri des
  événements, génération JSON du graphique) et délégation du rendu
  HTML au module `html_template`.
- **html_template** : rendu du rapport HTML (en-tête, CSS, sections
  données, avertissement, graphique Chart.js, pied de page). Ce module
  ne contient que de la présentation.
- **main** : point d'entrée ; délègue entièrement à `tide_calculator_run`.

## Dépendances

`main` dépend de `tide_calculator`.
`tide_calculator` dépend de `date`, `location` et `tide`.
`tide` dépend de `date`, `moon` et `location`.
`evaluation` dépend de `date`, `location`, `tide` et `moon`.
`evaluation_cli` dépend de `evaluation`.
`html_report` dépend de `date`, `location`, `tide` et `html_template`.
`html_template` dépend de `date`, `location` et `tide`.
`html_report_cli` dépend de `html_report`.
`location` dépend de rien.
`moon` dépend de `date`.
`date` n'a aucune dépendance interne.

Aucun module ne connaît les détails d'implémentation d'un autre au-delà
de son en-tête public.
