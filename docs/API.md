# API

## date

```c
typedef struct { int year; int month; int day; } Date;

int date_parse(const char *str, Date *out);
int date_is_valid(const Date *d);
int date_is_leap_year(int year);
long date_days_since_epoch(const Date *d);
```

- `date_parse` : parse `YYYY-MM-DD`. Retourne 0 si succès, -1 sinon.
- `date_is_valid` : retourne 1 si la date est valide, 0 sinon.
- `date_is_leap_year` : retourne 1 si l'année est bissextile.
- `date_days_since_epoch` : jours depuis 1970-01-01.

## moon

```c
double moon_transit_minutes_of_day(long days_since_epoch);
```

Retourne le moment du transit lunaire en minutes après minuit `[0,
1440)`.

## solar

```c
double solar_transit_minutes_of_day(long days_since_epoch);
double solar_amplitude_factor(const Date* date);
```

- `solar_transit_minutes_of_day` : retourne le moment du transit solaire
  (midi solaire moyen, avec équation du temps) en minutes après minuit
  `[0, 1440)`.
- `solar_amplitude_factor` : retourne le facteur d'amplitude de la marée
  solaire (S2) par rapport à la marée lunaire (M2) pour la date donnée.
  Valeur proche de 0 en morte-eau, proche de 0.46 en vive-eau.

## location

```c
typedef struct {
    const char *name;
    double latitude;
    double longitude;
    double default_lunitidal_interval_hours;
} Location;

const Location *location_default(void);
const Location *location_find_by_name(const char *name);
const Location *location_from_coordinates(double latitude, double longitude);
int location_load_config(const char *path);
int location_load_config_from_env(void);
void location_cleanup_config(void);
```

- `location_default` : retourne le lieu par défaut (Brest).
- `location_find_by_name` : recherche un lieu par nom. Retourne NULL si
  introuvable.
- `location_from_coordinates` : recherche une station par coordonnées.
  Retourne une station "Custom" si aucune correspondance exacte.
- `location_load_config` : charge des stations supplémentaires depuis un
  fichier de configuration (`nom,intervalle` par ligne).
- `location_load_config_from_env` : charge depuis la variable
  `TIDES_CONFIG` ou `~/.tidesrc` par défaut.
- `location_cleanup_config` : libère la mémoire allouée par le chargement
  de configuration.

## tide

```c
typedef struct { int hour; int minute; } TideTime;

typedef struct {
    TideTime high_tide_1;
    TideTime low_tide_1;
    TideTime high_tide_2;
    TideTime low_tide_2;
} TideTimes;

void tide_compute(const Date *date, const Location *location,
                  TideTimes *out);
```

Remplit `out` avec les heures des quatre marées du jour, par superposition
des constituants lunaires ($M_2$) et solaires ($S_2$) avec l'intervalle
lunitidal du lieu.

## tide_calculator

```c
int tide_calculator_run(int argc, char **argv);
void tide_calculator_print_usage(const char *program_name);
```

- `tide_calculator_run` : point d'entrée CLI. Retourne 0 si succès,
  non-zéro sinon.
- `tide_calculator_print_usage` : affiche l'aide.

## evaluation

```c
typedef struct {
    Date date;
    const Location *location;
    int reference_high_tide_1_minutes;
    int has_reference_high_tide_1;
    int reference_low_tide_1_minutes;
    int has_reference_low_tide_1;
} ReferenceTide;

typedef struct {
    const ReferenceTide *ref;
    TideTimes computed;
    int error_high_tide_1_minutes;
    int error_low_tide_1_minutes;
    int has_high_tide_1;
    int has_low_tide_1;
} EvaluationResult;

int evaluation_load_references(const char *path, ReferenceTide **out_refs);
void evaluation_evaluate(const ReferenceTide *ref, EvaluationResult *out);
void evaluation_free_references(ReferenceTide *refs);
void evaluation_print_report(const EvaluationResult *results, int count);
void evaluation_write_report(const char *path,
                             const EvaluationResult *results, int count);
```

- `evaluation_load_references` : charge un fichier CSV de références.
  Retourne le nombre d'entrées chargées.
- `evaluation_evaluate` : compare une référence avec le calcul du programme.
- `evaluation_free_references` : libère le tableau de références.
- `evaluation_print_report` : affiche le rapport de précision sur stdout.
- `evaluation_write_report` : écrit le rapport vers un fichier CSV.

## evaluation_cli

```c
int evaluation_cli_run(int argc, char **argv);
void evaluation_cli_print_usage(const char *program_name);
```

- `evaluation_cli_run` : point d'entrée CLI de `tides_eval`.
- `evaluation_cli_print_usage` : affiche l'aide.

## html_report

```c
int html_report_generate(const Date* date, const Location* location,
                        const TideTimes* tides, const char* path);
```

- `html_report_generate` : prépare les données de marée (heures, tri,
  génération JSON du graphique) et délègue le rendu HTML au module
  `html_template`. Retourne 0 si succès, -1 sinon.

## html_template

```c
typedef struct {
    const Date* date;
    const Location* location;
    const TideTimes* tides;
    const char* data_js;
} HtmlTemplateData;

int html_template_render(const HtmlTemplateData* data, const char* path);
```

- `html_template_render` : génère le fichier HTML complet (en-tête,
  CSS, sections données, avertissement, graphique Chart.js, pied de
  page) à partir des données fournies. Retourne 0 si succès, -1 sinon.

## html_report_cli

```c
int html_report_cli_run(int argc, char** argv);
void html_report_cli_print_usage(const char* program_name);
```

- `html_report_cli_run` : point d'entrée CLI de `tides_html`.
- `html_report_cli_print_usage` : affiche l'aide.

## Framework de tests (tests/support/test.h)

```c
#define TEST(name) void name(void)
#define RUN_TEST(test) ...
#define ASSERT(cond) ...
#define ASSERT_INT_EQ(expected, actual) ...
#define ASSERT_LONG_EQ(expected, actual) ...
#define ASSERT_DOUBLE_EQ(expected, actual, tol) ...
```

Chaque fichier de test définit des fonctions `TEST(...)` et les
enregistre via `RUN_TEST` dans `tests/run_tests.c`.
