/*
 * tide.c
 * Rôle : calcul des quatre marées du jour (haute 1, basse 1, haute 2,
 *        basse 2) par superposition harmonique des constituants lunaires
 *        (M2) et solaires (S2), échantillonnage sur 48h et détection des
 *        extrêmes locaux. Calcule aussi le coefficient de marée.
 */

#include "tide.h"
#include "coefficient.h"
#include "constants.h"
#include "date.h"
#include "location.h"
#include "moon.h"
#include "solar.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>

#define MINUTES_PER_DAY 1440
#define M2_PERIOD_MINUTES 745.23 /* periode lunaire M2 : ~12h25m */
#define S2_PERIOD_MINUTES 720.0  /* periode solaire S2 : 12h exacte */
#define SAMPLE_STEP_MINUTES 1.0
#define SAMPLE_DAYS 2.0 /* echantillonnage sur 48h pour couvrir le cycle */

/* Hauteur de marée relative à l'instant t (minutes depuis minuit jour J),
   par superposition des constituants M2 (lunaire) et S2 (solaire). */
static double tide_height(double t, double high_lunar,
                          double high_solar, /* NOLINT(bugprone-easily-swappable-parameters) */
                          double k) {
    double lunar = cos(2.0 * M_PI * (t - high_lunar) / M2_PERIOD_MINUTES);
    double solar = cos(2.0 * M_PI * (t - high_solar) / S2_PERIOD_MINUTES);
    return lunar + k * solar;
}

typedef struct {
    double minute;
    double height;
    int is_high;
} TideEvent;

static int compare_events_high(const void* a, const void* b) /* NOLINT(bugprone-easily-swappable-parameters) */ {
    const TideEvent* ea = (const TideEvent*)a;
    const TideEvent* eb = (const TideEvent*)b;
    if (ea->height < eb->height)
        return 1;
    if (ea->height > eb->height)
        return -1;
    return 0;
}

static int compare_events_low(const void* a, const void* b) /* NOLINT(bugprone-easily-swappable-parameters) */ {
    const TideEvent* ea = (const TideEvent*)a;
    const TideEvent* eb = (const TideEvent*)b;
    if (ea->height > eb->height)
        return 1;
    if (ea->height < eb->height)
        return -1;
    return 0;
}

static int normalize_minutes(double m) {
    long total = (long)lround(m);
    total %= MINUTES_PER_DAY;
    if (total < 0) {
        total += MINUTES_PER_DAY;
    }
    return (int)total;
}

/* Affine l'heure d'un extremum local par interpolation parabolique sur
   les 3 points equidistants (t-1, prev_h), (t, h), (t+1, next_h).
   Retourne le temps du sommet de la parabole, ou t si la courbe est plane. */
static double refine_peak(double t, double prev_h, double h, double next_h) {
    double denom = prev_h - 2.0 * h + next_h;
    if (denom == 0.0) {
        return t;
    }
    double delta = 0.5 * (prev_h - next_h) / denom;
    return t + delta;
}

static double normalize_to_day(double m) {
    while (m < 0.0) {
        m += MINUTES_PER_DAY;
    }
    while (m >= (double)MINUTES_PER_DAY) {
        m -= MINUTES_PER_DAY;
    }
    return m;
}

static TideTime minutes_to_time(int total_minutes) {
    TideTime t;
    t.hour = total_minutes / 60;
    t.minute = total_minutes % 60;
    return t;
}

void tide_compute_with_interval(const Date* date, const Location* location, double interval_override_hours,
                                TideTimes* out) {
    long days = date_days_since_epoch(date);
    double transit_l = moon_transit_minutes_of_day(days);
    double transit_s = solar_transit_minutes_of_day(days);

    const Location* loc = location != NULL ? location : location_default();
    double interval_l;
    if (interval_override_hours >= 0.0) {
        interval_l = interval_override_hours * 60.0;
    } else {
        interval_l = loc->default_lunitidal_interval_hours * 60.0;
    }

    double high_lunar = transit_l + interval_l;
    double high_solar = transit_s;
    double k = solar_amplitude_factor(date);

    /* Echantillonnage de la hauteur de marée sur 48h, toutes les minutes.
       On commence 12h avant minuit pour capturer les extremites proches
       du debut de jour. */
    int total_samples = (int)(SAMPLE_DAYS * MINUTES_PER_DAY / SAMPLE_STEP_MINUTES);
    double start_offset = -0.5 * MINUTES_PER_DAY; /* -12h */

    TideEvent* high_events = (TideEvent*)malloc((size_t)total_samples * sizeof(TideEvent));
    TideEvent* low_events = (TideEvent*)malloc((size_t)total_samples * sizeof(TideEvent));
    if (high_events == NULL || low_events == NULL) {
        free(high_events);
        free(low_events);
        out->high_tide_1 = minutes_to_time(0);
        out->low_tide_1 = minutes_to_time(0);
        out->high_tide_2 = minutes_to_time(0);
        out->low_tide_2 = minutes_to_time(0);
        out->coefficient = 0;
        return;
    }
    int high_count = 0;
    int low_count = 0;

    double prev_t = start_offset;
    double prev_h = tide_height(prev_t, high_lunar, high_solar, k);

    for (int i = 1; i < total_samples; i++) {
        double t = start_offset + i * SAMPLE_STEP_MINUTES;
        double h = tide_height(t, high_lunar, high_solar, k);

        /* Extremum local : changement de signe de la derivee approximee */
        if (i > 1) {
            double next_t = start_offset + (i + 1) * SAMPLE_STEP_MINUTES;
            double next_h = tide_height(next_t, high_lunar, high_solar, k);

            int is_high = (h > prev_h && h > next_h);
            int is_low = (h < prev_h && h < next_h);

            /* Affiner l'heure de l'extremum par interpolation parabolique
               pour gagner en precision sous-echantillonnee. */
            double t_refined = refine_peak(t, prev_h, h, next_h);
            t_refined = normalize_to_day(t_refined);

            if (is_high && t_refined >= 0.0 && t_refined < MINUTES_PER_DAY) {
                high_events[high_count].minute = t_refined;
                high_events[high_count].height = h;
                high_events[high_count].is_high = 1;
                high_count++;
            }
            if (is_low && t_refined >= 0.0 && t_refined < MINUTES_PER_DAY) {
                low_events[low_count].minute = t_refined;
                low_events[low_count].height = h;
                low_events[low_count].is_high = 0;
                low_count++;
            }
        }
        prev_h = h;
    }

    /* Trier : plus hautes marées d'abord, plus basses ensuite */
    qsort(high_events, (size_t)high_count, sizeof(TideEvent), compare_events_high);
    qsort(low_events, (size_t)low_count, sizeof(TideEvent), compare_events_low);

    /* Prendre les 2 plus hautes et 2 plus basses, triées par heure */
    TideEvent selected[4];
    int sel_count = 0;
    for (int i = 0; i < 2 && i < high_count; i++) {
        selected[sel_count++] = high_events[i];
    }
    for (int i = 0; i < 2 && i < low_count; i++) {
        selected[sel_count++] = low_events[i];
    }
    /* Trier par heure croissante */
    for (int i = 0; i < sel_count - 1; i++) {
        for (int j = i + 1; j < sel_count; j++) {
            if (selected[i].minute > selected[j].minute) {
                TideEvent tmp = selected[i];
                selected[i] = selected[j];
                selected[j] = tmp;
            }
        }
    }

    /* Remplir la sortie : high1, low1, high2, low2 dans l'ordre chronologique.
       Si on n'a pas assez d'evenements, remplir avec des valeurs par defaut. */
    int idx_high = 0;
    int idx_low = 0;
    for (int i = 0; i < sel_count; i++) {
        int total_min = normalize_minutes(selected[i].minute);
        TideTime tt = minutes_to_time(total_min);
        if (selected[i].is_high) {
            if (idx_high == 0) {
                out->high_tide_1 = tt;
                idx_high = 1;
            } else {
                out->high_tide_2 = tt;
                idx_high = 2;
            }
        } else {
            if (idx_low == 0) {
                out->low_tide_1 = tt;
                idx_low = 1;
            } else {
                out->low_tide_2 = tt;
                idx_low = 2;
            }
        }
    }

    /* Valeurs par defaut si manquants */
    if (idx_high == 0) {
        out->high_tide_1 = minutes_to_time(normalize_minutes(high_lunar));
    }
    if (idx_high == 1) {
        out->high_tide_2 = minutes_to_time(normalize_minutes(high_lunar + M2_PERIOD_MINUTES));
    }
    if (idx_low == 0) {
        out->low_tide_1 = minutes_to_time(normalize_minutes(high_lunar + 372.0));
    }
    if (idx_low == 1) {
        out->low_tide_2 = minutes_to_time(normalize_minutes(high_lunar + 372.0 + M2_PERIOD_MINUTES));
    }

    out->coefficient = coefficient_compute(date);

    free(high_events);
    free(low_events);
}

void tide_compute(const Date* date, const Location* location, TideTimes* out) {
    tide_compute_with_interval(date, location, -1.0, out);
}
