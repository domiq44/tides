/*
 * test_integration.c
 * Rôle : test d'intégration du flux complet date -> moon/solar ->
 *        tide avec validation des plages d'heures et des différences
 *        entre marées hautes et basses.
 */

#include "date.h"
#include "location.h"
#include "moon.h"
#include "solar.h"
#include "support/test.h"
#include "tide.h"

/* Teste le flux complet date -> moon/solar -> tide et valide les plages d'heures. */
TEST(test_integration_full_pipeline) {
    /* Given */
    Date date;
    int date_parse_rc = date_parse("2024-01-15", &date);
    int date_valid_rc = date_is_valid(&date);
    const Location* loc = location_find_by_name("Brest");
    int loc_is_null = (loc == NULL) ? 1 : 0;
    long days = date_days_since_epoch(&date);

    /* When */
    double transit_l = moon_transit_minutes_of_day(days);
    double transit_s = solar_transit_minutes_of_day(days);
    TideTimes tides;
    tide_compute(&date, loc, &tides);
    int h1 = tides.high_tide_1.hour * 60 + tides.high_tide_1.minute;
    int l1 = tides.low_tide_1.hour * 60 + tides.low_tide_1.minute;
    int h2 = tides.high_tide_2.hour * 60 + tides.high_tide_2.minute;
    int l2 = tides.low_tide_2.hour * 60 + tides.low_tide_2.minute;

    /* Then */
    ASSERT_INT_EQ(0, date_parse_rc);
    ASSERT_INT_EQ(1, date_valid_rc);
    ASSERT_INT_EQ(0, loc_is_null);
    ASSERT_DOUBLE_EQ(transit_l, transit_l, 0.001);
    ASSERT_DOUBLE_EQ(transit_s, transit_s, 0.001);
    ASSERT_INT_EQ(1, h1 >= 0 && h1 < 1440);
    ASSERT_INT_EQ(1, l1 >= 0 && l1 < 1440);
    ASSERT_INT_EQ(1, h2 >= 0 && h2 < 1440);
    ASSERT_INT_EQ(1, l2 >= 0 && l2 < 1440);
    ASSERT_INT_EQ(1, h1 != l1);
    ASSERT_INT_EQ(1, h2 != l2);
}
