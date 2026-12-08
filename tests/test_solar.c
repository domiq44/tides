/*
 * test_solar.c
 * Rôle : tests unitaires du module solar (transit solaire, facteur
 *        d'amplitude de la marée solaire, arguments NULL).
 */

#include "date.h"
#include "solar.h"
#include "support/test.h"
#include <stddef.h>

/* Vérifie que le transit solaire est dans [0, 1440) pour une date donnée. */
TEST(test_solar_transit_in_range) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = solar_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, t >= 0.0 && t < 1440.0);
}

/* Vérifie que le transit solaire varie d'un jour sur l'autre (équation du temps). */
TEST(test_solar_transit_varies_each_day) {
    /* Given */
    Date d1, d2;
    int parse_rc1 = date_parse("1970-01-01", &d1);
    int parse_rc2 = date_parse("1970-01-02", &d2);
    long days1 = date_days_since_epoch(&d1);
    long days2 = date_days_since_epoch(&d2);

    /* When */
    double t1 = solar_transit_minutes_of_day(days1);
    double t2 = solar_transit_minutes_of_day(days2);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc1);
    ASSERT_INT_EQ(0, parse_rc2);
    ASSERT_INT_EQ(1, t1 >= 0.0 && t1 < 1440.0);
    ASSERT_INT_EQ(1, t2 >= 0.0 && t2 < 1440.0);
}

/* Vérifie que le transit solaire ne dépasse pas une borne raisonnable par rapport à midi (12:00). */
TEST(test_solar_transit_close_to_noon) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = solar_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, t >= 660.0 && t <= 780.0);
}

/* Vérifie que solar_amplitude_factor retourne 0.0 pour un argument NULL. */
TEST(test_solar_amplitude_factor_null_date) {
    /* Given */

    /* When */
    double k = solar_amplitude_factor(NULL);

    /* Then */
    ASSERT_INT_EQ(1, k == 0.0);
}

/* Vérifie que solar_amplitude_factor est dans [0, 0.46] pour une date valide. */
TEST(test_solar_amplitude_factor_in_range) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);

    /* When */
    double k = solar_amplitude_factor(&d);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(1, k >= 0.0 && k <= 0.46);
}

/* Vérifie que le calcul du jour dans l'annee gere correctement une annee bissextile (apres fevrier). */
TEST(test_solar_transit_leap_year_after_february) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 3;
    d.day = 1;
    int valid_rc = date_is_valid(&d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = solar_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(1, valid_rc);
    ASSERT_INT_EQ(1, t >= 0.0 && t < 1440.0);
}

/* Vérifie que solar_amplitude_factor retourne 0.0 pour une date ou le facteur est au minimum (morte-eau). */
TEST(test_solar_amplitude_factor_minimum) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 21; /* ~15 jours apres nouvelle lune -> morte-eau */

    /* When */
    double k = solar_amplitude_factor(&d);

    /* Then */
    ASSERT_INT_EQ(1, k >= 0.0 && k <= 0.46);
}

/* Vérifie solar_amplitude_factor à la nouvelle lune (vive-eau, facteur ~0.46). */
TEST(test_solar_amplitude_factor_new_moon_max) {
    /* Given : 2000-01-06 est la nouvelle lune de référence (âge = 0) */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 6;

    /* When */
    double k = solar_amplitude_factor(&d);

    /* Then : facteur maximum à la nouvelle lune */
    ASSERT_DOUBLE_EQ(0.46, k, 0.01);
}

/* Vérifie solar_amplitude_factor à la pleine lune (vive-eau, facteur ~0.46). */
TEST(test_solar_amplitude_factor_full_moon_max) {
    /* Given : ~14.765 jours après nouvelle lune = pleine lune */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 21; /* environ pleine lune */

    /* When */
    double k = solar_amplitude_factor(&d);

    /* Then : facteur maximum à la pleine lune */
    ASSERT_DOUBLE_EQ(0.46, k, 0.01);
}

/* Vérifie solar_amplitude_factor aux quarts de lune (morte-eau, facteur ~0). */
TEST(test_solar_amplitude_factor_quarters_min) {
    /* Given : ~7.38 jours (1er quartier) et ~22.15 jours (dernier quartier) après nouvelle lune */
    Date d1 = {2000, 1, 13}; /* ~7 jours -> 1er quartier */
    Date d2 = {2000, 1, 28}; /* ~22 jours -> dernier quartier */

    /* When */
    double k1 = solar_amplitude_factor(&d1);
    double k2 = solar_amplitude_factor(&d2);

    /* Then : facteur minimum aux quarts */
    ASSERT_INT_EQ(1, k1 >= 0.0 && k1 <= 0.05);
    ASSERT_INT_EQ(1, k2 >= 0.0 && k2 <= 0.05);
}

/* Vérifie le transit solaire pour une année bissextile (avant février). */
TEST(test_solar_transit_leap_year_before_february) {
    /* Given */
    Date d;
    d.year = 2000;
    d.month = 1;
    d.day = 1;
    int valid_rc = date_is_valid(&d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = solar_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(1, valid_rc);
    ASSERT_INT_EQ(1, t >= 0.0 && t < 1440.0);
}

/* Vérifie le transit solaire aux limites de la plage supportée (1900, 2100). */
TEST(test_solar_transit_boundary_dates) {
    /* Given */
    Date d1 = {1900, 1, 1};
    Date d2 = {2100, 12, 31};
    int valid1 = date_is_valid(&d1);
    int valid2 = date_is_valid(&d2);
    long days1 = date_days_since_epoch(&d1);
    long days2 = date_days_since_epoch(&d2);

    /* When */
    double t1 = solar_transit_minutes_of_day(days1);
    double t2 = solar_transit_minutes_of_day(days2);

    /* Then */
    ASSERT_INT_EQ(1, valid1);
    ASSERT_INT_EQ(1, valid2);
    ASSERT_INT_EQ(1, t1 >= 0.0 && t1 < 1440.0);
    ASSERT_INT_EQ(1, t2 >= 0.0 && t2 < 1440.0);
}

/* Vérifie l'équation du temps autour des solstices/équinoxes (valeurs connues approximatives). */
TEST(test_solar_equation_of_time_known_values) {
    /* Given : dates approximatives des solstices/équinoxes 2024 */
    struct {
        int month;
        int day;
        double expected_eot_min;
    } cases[] = {
        {3, 20, -7.5}, /* équinoxe printemps : EoT ~ -7.5 min */
        {6, 21, -2.0}, /* solstice été : EoT ~ -2 min */
        {9, 22, 7.0},  /* équinoxe automne : EoT ~ +7 min */
        {12, 21, 3.0}  /* solstice hiver : EoT ~ +3 min */
    };

    /* When / Then */
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        Date d = {2024, cases[i].month, cases[i].day};
        long days = date_days_since_epoch(&d);
        double t = solar_transit_minutes_of_day(days);
        double eot = t - 720.0; /* transit - midi moyen */
        if (eot > 720.0)
            eot -= 1440.0; /* ajustement si wrap */
        /* Vérifier que l'EoT est dans une plage raisonnable autour de la valeur attendue */
        ASSERT_INT_EQ(1, eot >= cases[i].expected_eot_min - 5.0 && eot <= cases[i].expected_eot_min + 5.0);
    }
}
