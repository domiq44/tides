/*
 * test_tide.c
 * Rôle : tests unitaires du module tide (intervalle par défaut,
 *        différences entre ports, marée basse vs haute, passage minuit,
 *        dérive jour à jour, lieu NULL).
 */

#include "date.h"
#include "location.h"
#include "test.h"
#include "tide.h"

/* Vérifie que la première marée haute utilise l'intervalle lunitidal du lieu (Brest = 2,5 h). */
TEST(test_tide_uses_location_default_interval) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* brest = location_find_by_name("Brest");
    TideTimes t;

    /* When */
    tide_compute(&d, brest, &t);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(2, t.high_tide_1.hour);
    ASSERT_INT_EQ(1, t.high_tide_1.minute);
}

/* Vérifie que deux ports différents donnent des heures de marée haute différentes. */
TEST(test_tide_different_locations_give_different_high_tides) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");
    const Location* le_havre = location_find_by_name("Le Havre");
    TideTimes t_marseille;
    TideTimes t_le_havre;

    /* When */
    tide_compute(&d, marseille, &t_marseille);
    tide_compute(&d, le_havre, &t_le_havre);
    int m = t_marseille.high_tide_1.hour * 60 + t_marseille.high_tide_1.minute;
    int lh = t_le_havre.high_tide_1.hour * 60 + t_le_havre.high_tide_1.minute;

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(0 * 60 + 4, m);
    ASSERT_INT_EQ(2 * 60 + 31, lh);
}

/* Vérifie que la marée basse est différente de la marée haute et dans la journée. */
TEST(test_tide_low_tide_is_different_from_high) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");
    TideTimes t;

    /* When */
    tide_compute(&d, marseille, &t);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    int h = t.high_tide_1.hour * 60 + t.high_tide_1.minute;
    int l = t.low_tide_1.hour * 60 + t.low_tide_1.minute;
    ASSERT_INT_EQ(1, h != l);
    ASSERT_INT_EQ(1, h >= 0 && h < 1440);
    ASSERT_INT_EQ(1, l >= 0 && l < 1440);
}

/* Vérifie que la seconde marée haute est correctement calculée (Marseille le 1970-01-01 = 12:29). */
TEST(test_tide_second_tides_wrap_midnight) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    const Location* marseille = location_find_by_name("Marseille");
    TideTimes t;

    /* When */
    tide_compute(&d, marseille, &t);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(12, t.high_tide_2.hour);
    ASSERT_INT_EQ(29, t.high_tide_2.minute);
}

/* Vérifie que la marée haute change d'un jour à l'autre (dérive lunaire). */
TEST(test_tide_next_day_transit_later) {
    /* Given */
    Date d1, d2;
    int parse_rc1 = date_parse("1970-01-01", &d1);
    int parse_rc2 = date_parse("1970-01-02", &d2);
    const Location* loc = location_find_by_name("Brest");
    TideTimes t1, t2;

    /* When */
    tide_compute(&d1, loc, &t1);
    tide_compute(&d2, loc, &t2);
    int m1 = t1.high_tide_1.hour * 60 + t1.high_tide_1.minute;
    int m2 = t2.high_tide_1.hour * 60 + t2.high_tide_1.minute;

    /* Then */
    ASSERT_INT_EQ(0, parse_rc1);
    ASSERT_INT_EQ(0, parse_rc2);
    ASSERT_INT_EQ(1, m1 != m2);
}

/* Vérifie que tide_compute() avec location==NULL utilise le lieu par défaut. */
TEST(test_tide_null_location_uses_default) {
    /* Given */
    Date d;
    int parse_rc = date_parse("1970-01-01", &d);
    TideTimes t_default;
    TideTimes t_null;

    /* When */
    tide_compute(&d, location_default(), &t_default);
    tide_compute(&d, NULL, &t_null);

    /* Then */
    ASSERT_INT_EQ(0, parse_rc);
    ASSERT_INT_EQ(t_default.high_tide_1.hour, t_null.high_tide_1.hour);
    ASSERT_INT_EQ(t_default.high_tide_1.minute, t_null.high_tide_1.minute);
}
