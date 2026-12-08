/*
 * run_tests.c
 * Rôle : point d'entrée de l'exécutable de tests unitaires. Enregistre et
 *        exécute l'ensemble des 88 tests (unitaires et d'intégration)
 *        puis affiche le récapitulatif.
 */

#include "support/test.h"
#include "tests.h"
#include <stdio.h>

int main(void) {
    printf("Tides unit tests\n================\n\n");

    printf("-- location --\n");
    RUN_TEST(test_location_default_returns_first_location);
    RUN_TEST(test_location_find_by_name_known_brest);
    RUN_TEST(test_location_find_by_name_known_marseille);
    RUN_TEST(test_location_find_by_name_known_french_ports);
    RUN_TEST(test_location_find_by_name_unknown_returns_null);
    RUN_TEST(test_location_builtin_intervals_are_different);
    RUN_TEST(test_location_load_config_valid);
    RUN_TEST(test_location_load_config_missing_file);
    RUN_TEST(test_location_load_config_null_path);
    RUN_TEST(test_location_load_config_line_without_comma);
    RUN_TEST(test_location_load_config_invalid_interval);
    RUN_TEST(test_location_from_coordinates_unknown);
    RUN_TEST(test_location_load_config_from_env);
    RUN_TEST(test_location_cleanup_config);

    printf("\n-- date --\n");
    RUN_TEST(test_date_parse_valid_iso);
    RUN_TEST(test_date_parse_valid_leap_feb29);
    RUN_TEST(test_date_parse_rejects_bad_format);
    RUN_TEST(test_date_parse_rejects_invalid_calendar_date);
    RUN_TEST(test_date_is_leap_year);
    RUN_TEST(test_date_days_since_epoch);
    RUN_TEST(test_date_from_days_roundtrip);
    RUN_TEST(test_date_from_days_rejects_out_of_range);
    RUN_TEST(test_date_from_days_null_pointer);

    printf("\n-- moon --\n");
    RUN_TEST(test_moon_transit_reference_date);
    RUN_TEST(test_moon_transit_drifts_later_each_day);
    RUN_TEST(test_moon_transit_wraps_midnight);

    printf("\n-- solar --\n");
    RUN_TEST(test_solar_transit_in_range);
    RUN_TEST(test_solar_transit_varies_each_day);
    RUN_TEST(test_solar_transit_close_to_noon);
    RUN_TEST(test_solar_transit_leap_year_after_february);
    RUN_TEST(test_solar_amplitude_factor_null_date);
    RUN_TEST(test_solar_amplitude_factor_in_range);
    RUN_TEST(test_solar_amplitude_factor_minimum);
    RUN_TEST(test_solar_amplitude_factor_new_moon_max);
    RUN_TEST(test_solar_amplitude_factor_full_moon_max);
    RUN_TEST(test_solar_amplitude_factor_quarters_min);
    RUN_TEST(test_solar_transit_leap_year_before_february);
    RUN_TEST(test_solar_transit_boundary_dates);
    RUN_TEST(test_solar_equation_of_time_known_values);

    printf("\n-- tide --\n");
    RUN_TEST(test_tide_uses_location_default_interval);
    RUN_TEST(test_tide_different_locations_give_different_high_tides);
    RUN_TEST(test_tide_low_tide_is_different_from_high);
    RUN_TEST(test_tide_second_tides_wrap_midnight);
    RUN_TEST(test_tide_next_day_transit_later);
    RUN_TEST(test_tide_null_location_uses_default);

    printf("\n-- coefficient --\n");
    RUN_TEST(test_coefficient_moon_age_null_date);
    RUN_TEST(test_coefficient_compute_null_date);
    RUN_TEST(test_coefficient_moon_age_reference_date);
    RUN_TEST(test_coefficient_compute_in_range);
    RUN_TEST(test_coefficient_compute_new_moon);
    RUN_TEST(test_coefficient_compute_quarter_moon);

    printf("\n-- tide_calculator --\n");
    RUN_TEST(test_calculator_rejects_no_args);
    RUN_TEST(test_calculator_rejects_invalid_date);
    RUN_TEST(test_calculator_accepts_valid_date);
    RUN_TEST(test_calculator_accepts_valid_date_with_location);
    RUN_TEST(test_calculator_accepts_valid_date_with_marseille);
    RUN_TEST(test_calculator_accepts_valid_date_with_interval);

    printf("\n-- utils --\n");
    RUN_TEST(test_utils_sort_int_pairs_sorts_by_key);
    RUN_TEST(test_utils_sort_int_pairs_already_sorted);
    RUN_TEST(test_utils_sort_int_pairs_single_element);

    printf("\n-- evaluation --\n");
    RUN_TEST(test_evaluation_load_references_valid);
    RUN_TEST(test_evaluation_load_references_missing_file);
    RUN_TEST(test_evaluation_load_references_empty);
    RUN_TEST(test_evaluation_load_references_null_args);
    RUN_TEST(test_evaluation_load_references_invalid_date);
    RUN_TEST(test_evaluation_evaluate_no_reference);
    RUN_TEST(test_evaluation_evaluate_with_reference);
    RUN_TEST(test_evaluation_evaluate_null_args);
    RUN_TEST(test_evaluation_evaluate_wrap_midnight_error);
    RUN_TEST(test_evaluation_print_report_no_crash);
    RUN_TEST(test_evaluation_write_report_no_path);
    RUN_TEST(test_evaluation_write_report_null_args);
    RUN_TEST(test_evaluation_evaluate_only_high_tide);
    RUN_TEST(test_evaluation_evaluate_only_low_tide);
    RUN_TEST(test_evaluation_print_report_with_and_without_ref);
    RUN_TEST(test_evaluation_write_report_csv);
    RUN_TEST(test_evaluation_write_report_zero_count);

    printf("\n-- html_report --\n");
    RUN_TEST(test_html_report_generate_success);
    RUN_TEST(test_html_report_generate_null_date);
    RUN_TEST(test_html_report_generate_null_tides);
    RUN_TEST(test_html_report_generate_null_path);
    RUN_TEST(test_html_report_generate_contains_input_data);
    RUN_TEST(test_html_report_generate_invalid_path);

    printf("\n-- html_template --\n");
    RUN_TEST(test_html_template_render_success);
    RUN_TEST(test_html_template_render_null_args);
    RUN_TEST(test_html_template_render_contains_data);

    printf("\n-- integration --\n");
    RUN_TEST(test_integration_full_pipeline);
    RUN_TEST(test_integration_cli_end_to_end);

    return test_summary();
}
