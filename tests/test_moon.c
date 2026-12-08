/*
 * test_moon.c
 * Rôle : tests unitaires du module moon (transit lunaire à la date
 *        de référence, dérive quotidienne, passage minuit).
 */

#include "date.h"
#include "moon.h"
#include "support/test.h"

/* Vérifie que le transit lunaire vaut 12:00 le 1970-01-01 (date de référence). */
TEST(test_moon_transit_reference_date) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = moon_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_DOUBLE_EQ(720.0, t, 0.01);
}

/* Vérifie que le transit lunaire décale de ~50,467 min d'un jour sur l'autre. */
TEST(test_moon_transit_drifts_later_each_day) {
    /* Given */
    Date d1, d2;
    int parse_rc1 = date_parse("1970-01-01", &d1);
    int parse_rc2 = date_parse("1970-01-02", &d2);
    long days1 = date_days_since_epoch(&d1);
    long days2 = date_days_since_epoch(&d2);

    /* When */
    double t1 = moon_transit_minutes_of_day(days1);
    double t2 = moon_transit_minutes_of_day(days2);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc1);
    ASSERT_INT_EQ(0, parse_rc2);
    ASSERT_DOUBLE_EQ(t1 + 50.467, t2, 0.01);
}

/* Vérifie le passage minuit du transit lunaire (720 + 15*50,467 mod 1440 ≈ 00:37). */
TEST(test_moon_transit_wraps_midnight) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-16", &d);
    long days = date_days_since_epoch(&d);

    /* When */
    double t = moon_transit_minutes_of_day(days);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    /* 720 + 15*50.467 = 1477.005 -> mod 1440 = 37.005 (00:37) */
    ASSERT_DOUBLE_EQ(37.0, t, 0.5);
}
