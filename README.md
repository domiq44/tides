# Marées - Programme C

⚠️  **AVERTISSEMENT IMPORTANT** : ce programme est un modèle d'équilibre
statique simplifié. Les heures de marée affichées peuvent présenter des
écarts de plusieurs heures par rapport à la réalité. **Ne pas utiliser pour
la navigation.** Consultez les tables officielles (SHOM pour la France,
NOAA pour les États-Unis, BODC pour le Royaume-Uni).

Programme C (C11) permettant d'estimer l'heure des marées pour une date
donnée, en respectant le principe de responsabilité unique (SRP). Les
heures de marée dépendent du lieu (station de marée) choisi.

## Structure du projet

```text
tides/
├── README.md
├── Makefile
├── CMakeLists.txt
├── include/            # En-têtes publics des modules
│   ├── date.h
│   ├── moon.h
│   ├── location.h
│   ├── tide.h
│   ├── tide_calculator.h
│   ├── evaluation.h
│   ├── evaluation_cli.h
│   ├── html_report.h
│   ├── html_report_cli.h
│   └── html_template.h
├── src/                # Implémentations des modules
│   ├── main.c
│   ├── date.c
│   ├── moon.c
│   ├── solar.c
│   ├── location.c
│   ├── tide.c
│   ├── tide_calculator.c
│   ├── evaluation.c
│   ├── evaluation_cli.c
│   ├── evaluation_main.c
│   ├── html_report.c
│   ├── html_report_cli.c
│   ├── html_report_main.c
│   └── html_template.c
├── tests/              # Tests unitaires
│   ├── tests.h
│   ├── run_tests.c
│   ├── test_date.c
│   ├── test_moon.c
│   ├── test_location.c
│   ├── test_tide.c
│   ├── test_tide_calculator.c
│   ├── test_integration.c
│   ├── test_integration_cli.c
│   └── support/        # Framework de tests maison
│       └── test.h
└── docs/               # Documentation (un document par responsabilité)
    ├── ARCHITECTURE.md
    ├── USAGE.md
    ├── API.md
    ├── LOCATION.md
    ├── EVALUATION.md
    ├── PHYSIQUE.md
    ├── PROCEDURE_EVALUATION.md
    ├── QUALITE.md
    └── COVERAGE.md
```

## Compilation

```bash
make
```

## Utilisation

```bash
./build/tides YYYY-MM-DD [lieu | intervalle_lunitidal_en_heures]
```

Exemple :

```text
./build/tides 2024-01-15 Brest
```

Pour générer un rapport HTML, les fichiers statiques du répertoire `web/`
(`template.html`, `style.css`, `chart.js`) doivent être accessibles depuis le
répertoire de travail courant (ou installés à côté de l'exécutable) :

```bash
./build/tides_html 2024-01-15 Brest tide_report.html
```

Le rapport HTML inclut :
- Les données d'entrée (date, lieu, intervalle lunitidal)
- Les données de sortie (4 heures de marée, coefficient)
- Un avertissement sur la précision du modèle simplifié
- Un graphique interactif (Chart.js) avec :
  - Des verticales en pointillé aux heures des marées hautes (rouge) et basses (verte)
  - L'heure affichée à chaque intersection de la courbe avec l'axe des X (y = 0)

```bash
./build/tides_html 2024-07-17 Brest marées_2024-07-17.html
xdg-open marées_2024-07-17.html
```

## Tests unitaires

```bash
make test
```

Chaque module dispose de son propre fichier de test, avec une fonction de
test par scénario.

## Modules et responsabilité unique (SRP)

- **date** : parsing et manipulation des dates calendaires.
- **moon** : calcul du transit lunaire (culmination de la lune).
- **solar** : calcul du transit solaire et du facteur d'amplitude (équation du temps).
- **location** : station de marée et intervalle lunitidal par défaut.
- **tide** : calcul des heures de marées hautes et basses à partir du
  transit lunaire et d'un lieu.
- **tide_calculator** : interface en ligne de commande (parsing des
  arguments, affichage).
- **evaluation** : chargement de références, comparaison calcul vs
  référence, calcul des écarts, rapport de précision.
- **evaluation_cli** : interface CLI de l'outil d'évaluation (`tides_eval`).
- **html_report** : préparation des données de marée (heures, tri,
  génération JSON du graphique) et délégation du rendu HTML au module
  `html_template`.
- **html_template** : rendu du rapport HTML (en-tête, CSS, sections
  données, avertissement, graphique Chart.js, pied de page). Ce module
  ne contient que de la présentation.
- **html_report_cli** : interface CLI de l'outil HTML (`tides_html`).
- **main** : point d'entrée, délègue à `tide_calculator`.

## Modèle

Le modèle est une approximation de l'équilibre statique lunaire-solaire :
il prend en compte le constituant lunaire ($M_2$) et le constituant
solaire ($S_2$) avec un facteur d'amplitude variable selon l'âge de la
Lune (vive-eau / morte-eau). Les heures de marée sont calculées par
superposition harmonique de ces deux constituants.

⚠️  **Limites du modèle** :

- L'intervalle lunitidal est **fixe** par lieu (il varie en réalité avec
  l'âge de la marée et la déclinaison lunaire).
- Les **effets bathymétriques locaux** (forme de la côte, baies,
  estuaires, fonds marins) ne sont pas modélisés.
- Les **effets météorologiques** (pression atmosphérique, vent, surcote)
  ne sont pas pris en compte.
- Les **constituants harmoniques mineurs** ($K_1$, $O_1$, $P_1$, etc.)
  ne sont pas inclus.

Résultat : des écarts de plusieurs heures sont possibles selon le lieu
et la date. Sur le port de Brest (données SHOM décembre 2026), l'écart
moyen constaté est de plus de 6 heures sur la marée haute et la marée
basse.

Les résultats sont **indicatifs uniquement**, non destinés à la
navigation.

## Documentation

| Document | Contenu |
|----------|---------|
| [ARCHITECTURE.md](docs/ARCHITECTURE.md) | Architecture et modules du projet |
| [API.md](docs/API.md) | Référence des API publiques (date, moon, solar, location, tide, evaluation, html_report) |
| [COVERAGE.md](docs/COVERAGE.md) | Couverture de code (rapport gcovr) |
| [EVALUATION.md](docs/EVALUATION.md) | Évaluation de précision et procédure |
| [HTML_REPORT.md](docs/HTML_REPORT.md) | Génération du rapport HTML (module html_report) |
| [LOCATION.md](docs/LOCATION.md) | Stations de marée (24 ports français, config externe) |
| [PHYSIQUE.md](docs/PHYSIQUE.md) | Modèle physique de marée (superposition M2+S2) |
| [PROCEDURE_EVALUATION.md](docs/PROCEDURE_EVALUATION.md) | Procédure d'évaluation de précision |
| [QUALITE.md](docs/QUALITE.md) | Pipeline qualité (format, lint, cppcheck, tests, sanitizers) |
| [USAGE.md](docs/USAGE.md) | Utilisation en ligne de commande |
