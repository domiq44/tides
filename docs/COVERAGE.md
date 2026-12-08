# Couverture de code

Le projet utilise **gcovr** (sur la base de gcov) pour mesurer la
couverture de code par les tests. Le rapport est présenté module par
module pour une lecture facile.

## Cibles Makefile

| Cible | Description |
| --- | --- |
| `make coverage` | Compile avec `--coverage`, lance tests, rapport. |
| `make coverage-html` | Génère le rapport HTML dans `coverage/index.html`. |
| `make coverage-clean` | Supprime les fichiers de couverture. |

## Lancement

```bash
make coverage
```

Le rapport texte affiche, pour chaque fichier source, le nombre de
lignes, le nombre de lignes exécutées, le pourcentage de couverture
et les lignes non couvertes.

Exemple de sortie :

```text
File                                         Lines     Exec  Cover   Missing
src/evaluation.c                               166       95    57%   17,20,25-28,...
src/location.c                                 102       78    76%   65,73,...
src/coefficient.c                               26       22    84%   19,33,...
src/moon.c                                   7        6    85%   13
src/date.c                                      44       39    88%   40,56,...
src/tide_calculator.c                           46       41    89%   50-54,...
src/tide.c                                      25       24    96%   17
src/html_report.c                              139      138    99%   71
TOTAL                                          555      443    79%
```

## Rapport HTML (module par module)

```bash
make coverage-html
```

Ouvrez `coverage/index.html` dans un navigateur. Le rapport HTML offre :

- une vue d'ensemble par module (fichier),
- le détail ligne par ligne avec coloration (vert = couvert, rouge = non couvert),
- les pourcentages de lignes, fonctions et branches.

Les fichiers de tests sont exclus du rapport pour ne mesurer que la
couverture du code de production.

## Nettoyage

```bash
make coverage-clean
```

Supprime les fichiers `.gcda`, `.gcno` et le répertoire `coverage/`.

## Couverture actuelle

| Module | Lignes | Exécutées | Couverture |
| --- | --- | --- | --- |
| `src/evaluation.c` | 166 | 95 | 57% |
| `src/location.c` | 102 | 78 | 76% |
| `src/coefficient.c` | 26 | 22 | 84% |
| `src/moon.c` | 7 | 6 | 85% |
| `src/date.c` | 44 | 39 | 88% |
| `src/tide_calculator.c` | 46 | 41 | 89% |
| `src/tide.c` | 25 | 24 | 96% |
| `src/html_report.c` | 139 | 138 | 99% |
| **TOTAL** | **555** | **443** | **79%** |

Les fonctions sont couvertes à 92% et les branches à 67%.

## Amélioration de la couverture

Pour améliorer la couverture, il suffit d'ajouter des tests unitaires
qui exercent les chemins non couverts (lignes manquantes affichées
dans le rapport). Chaque module dispose de son propre fichier de test
dans `tests/`, conformément au principe de responsabilité unique
(SRP).

Les fichiers de build (`build/`, `coverage/`, `*.gcda`, `*.gcno`) sont
ignorés par Git (voir `.gitignore`).
