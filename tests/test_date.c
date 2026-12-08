/*
 * test_date.c
 * Rôle : tests unitaires du module date (parsing ISO, validation
 *        calendaire, années bissextiles, jours depuis l'époque).
 */

#include "date.h"
#include "support/test.h"
#include <stddef.h>

/* Vérifie le parsing d'une date ISO valide (2024-01-15). */
TEST(test_date_parse_valid_iso) {
    /* Given */
    const char* date_str = "2024-01-15";
    Date d;

    /* When */
    int rc = date_parse(date_str, &d);

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(2024, d.year);
    ASSERT_INT_EQ(1, d.month);
    ASSERT_INT_EQ(15, d.day);
}

/* Vérifie l'acceptation du 29 février d'une année bissextile (2024). */
TEST(test_date_parse_valid_leap_feb29) {
    /* Given */
    const char* date_str = "2024-02-29";
    Date d;

    /* When */
    int rc = date_parse(date_str, &d);

    /* Then */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(29, d.day);
}

/* Vérifie le rejet des formats de date invalides (séparateurs, champs vides, NULL). */
TEST(test_date_parse_rejects_bad_format) {
    /* Given */
    const char* bad_dates[] = {"15-01-2024", "2024/01/15", "2024-1-15", "abcd-ef-gh", "", NULL, "2024-01-15extra"};
    int results[7];
    Date d;

    /* When */
    for (size_t i = 0; i < sizeof(bad_dates) / sizeof(bad_dates[0]); i++) {
        results[i] = date_parse(bad_dates[i], &d);
    }

    /* Then */
    for (size_t i = 0; i < sizeof(bad_dates) / sizeof(bad_dates[0]); i++) {
        ASSERT_INT_EQ(-1, results[i]);
    }
}

/* Vérifie le rejet des dates calendaires impossibles (29 fév non bissextile, mois/jour hors limites). */
TEST(test_date_parse_rejects_invalid_calendar_date) {
    /* Given */
    const char* bad_dates[] = {"2023-02-29", "2024-13-01", "2024-00-01", "2024-01-32", "2024-01-00"};
    int results[5];
    Date d;

    /* When */
    for (size_t i = 0; i < sizeof(bad_dates) / sizeof(bad_dates[0]); i++) {
        results[i] = date_parse(bad_dates[i], &d);
    }

    /* Then */
    for (size_t i = 0; i < sizeof(bad_dates) / sizeof(bad_dates[0]); i++) {
        ASSERT_INT_EQ(-1, results[i]);
    }
}

/* Vérifie la détection des années bissextiles (2024, 2000, 1600 oui ; 1900, 2023 non). */
TEST(test_date_is_leap_year) {
    /* Given */
    struct {
        int year;
        int expected;
    } cases[] = {{2024, 1}, {2000, 1}, {1600, 1}, {1900, 0}, {2023, 0}};
    int results[5];

    /* When */
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        results[i] = date_is_leap_year(cases[i].year);
    }

    /* Then */
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        ASSERT_INT_EQ(cases[i].expected, results[i]);
    }
}

/* Vérifie le calcul du nombre de jours depuis 1970-01-01 (0, 10957, 19737). */
TEST(test_date_days_since_epoch) {
    /* Given */
    const char* dates[] = {"1970-01-01", "2000-01-01", "2024-01-15"};
    const long expected[] = {0, 10957, 19737};
    int parse_rc[3];
    Date d;
    long days[3];

    /* When */
    for (size_t i = 0; i < sizeof(dates) / sizeof(dates[0]); i++) {
        parse_rc[i] = date_parse(dates[i], &d);
        days[i] = date_days_since_epoch(&d);
    }

    /* Then */
    for (size_t i = 0; i < sizeof(dates) / sizeof(dates[0]); i++) {
        ASSERT_INT_EQ(0, parse_rc[i]);
        ASSERT_LONG_EQ(expected[i], days[i]);
    }
}

/* Vérifie la conversion inverse : jours depuis époque -> Date (roundtrip). */
TEST(test_date_from_days_roundtrip) {
    /* Given */
    const char* dates[] = {"1970-01-01", "2000-01-01", "2024-01-15", "2024-02-29", "2100-12-31"};
    int parse_rc[5];
    Date d;
    long days[5];
    Date d2;
    int from_days_rc[5];

    /* When */
    for (size_t i = 0; i < sizeof(dates) / sizeof(dates[0]); i++) {
        parse_rc[i] = date_parse(dates[i], &d);
        days[i] = date_days_since_epoch(&d);
        from_days_rc[i] = date_from_days(days[i], &d2);
    }

    /* Then */
    for (size_t i = 0; i < sizeof(dates) / sizeof(dates[0]); i++) {
        ASSERT_INT_EQ(0, parse_rc[i]);
        ASSERT_INT_EQ(0, from_days_rc[i]);
        ASSERT_INT_EQ(d.year, d2.year);
        ASSERT_INT_EQ(d.month, d2.month);
        ASSERT_INT_EQ(d.day, d2.day);
    }
}

/* Vérifie le rejet des jours hors plage valide (avant 1900, après 2100). */
TEST(test_date_from_days_rejects_out_of_range) {
    /* Given */
    long days_before = date_days_since_epoch(&(Date){1899, 12, 31});
    long days_after = date_days_since_epoch(&(Date){2101, 1, 1});
    Date d;
    int rc_before, rc_after;

    /* When */
    rc_before = date_from_days(days_before, &d);
    rc_after = date_from_days(days_after, &d);

    /* Then */
    ASSERT_INT_EQ(-1, rc_before);
    ASSERT_INT_EQ(-1, rc_after);
}

/* Vérifie le rejet d'un pointeur NULL. */
TEST(test_date_from_days_null_pointer) {
    /* Given */
    long days = 0;
    int rc;

    /* When */
    rc = date_from_days(days, NULL);

    /* Then */
    ASSERT_INT_EQ(-1, rc);
}
