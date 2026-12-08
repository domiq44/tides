#ifndef TESTS_H
#define TESTS_H

#include "support/test.h"

/* location */
extern void test_location_default_returns_first_location(void);
extern void test_location_find_by_name_known_brest(void);
extern void test_location_find_by_name_known_marseille(void);
extern void test_location_find_by_name_known_french_ports(void);
extern void test_location_find_by_name_unknown_returns_null(void);
extern void test_location_builtin_intervals_are_different(void);
extern void test_location_load_config_valid(void);
extern void test_location_load_config_missing_file(void);
extern void test_location_load_config_null_path(void);
extern void test_location_load_config_line_without_comma(void);
extern void test_location_load_config_invalid_interval(void);
extern void test_location_from_coordinates_unknown(void);
extern void test_location_load_config_from_env(void);
extern void test_location_cleanup_config(void);

/* date */
extern void test_date_parse_valid_iso(void);
extern void test_date_parse_valid_leap_feb29(void);
extern void test_date_parse_rejects_bad_format(void);
extern void test_date_parse_rejects_invalid_calendar_date(void);
extern void test_date_is_leap_year(void);
extern void test_date_days_since_epoch(void);
extern void test_date_from_days_roundtrip(void);
extern void test_date_from_days_rejects_out_of_range(void);
extern void test_date_from_days_null_pointer(void);

/* moon */
extern void test_moon_transit_reference_date(void);
extern void test_moon_transit_drifts_later_each_day(void);
extern void test_moon_transit_wraps_midnight(void);

/* solar */
extern void test_solar_transit_in_range(void);
extern void test_solar_transit_varies_each_day(void);
extern void test_solar_transit_close_to_noon(void);
extern void test_solar_transit_leap_year_after_february(void);
extern void test_solar_amplitude_factor_null_date(void);
extern void test_solar_amplitude_factor_in_range(void);
extern void test_solar_amplitude_factor_minimum(void);
extern void test_solar_amplitude_factor_new_moon_max(void);
extern void test_solar_amplitude_factor_full_moon_max(void);
extern void test_solar_amplitude_factor_quarters_min(void);
extern void test_solar_transit_leap_year_before_february(void);
extern void test_solar_transit_boundary_dates(void);
extern void test_solar_equation_of_time_known_values(void);

/* tide */
extern void test_tide_uses_location_default_interval(void);
extern void test_tide_different_locations_give_different_high_tides(void);
extern void test_tide_low_tide_is_different_from_high(void);
extern void test_tide_second_tides_wrap_midnight(void);
extern void test_tide_next_day_transit_later(void);
extern void test_tide_null_location_uses_default(void);

/* coefficient */
extern void test_coefficient_moon_age_null_date(void);
extern void test_coefficient_compute_null_date(void);
extern void test_coefficient_moon_age_reference_date(void);
extern void test_coefficient_compute_in_range(void);
extern void test_coefficient_compute_new_moon(void);
extern void test_coefficient_compute_quarter_moon(void);

/* tide_calculator */
extern void test_calculator_rejects_no_args(void);
extern void test_calculator_rejects_invalid_date(void);
extern void test_calculator_accepts_valid_date(void);
extern void test_calculator_accepts_valid_date_with_location(void);
extern void test_calculator_accepts_valid_date_with_marseille(void);
extern void test_calculator_accepts_valid_date_with_interval(void);

/* utils */
extern void test_utils_sort_int_pairs_sorts_by_key(void);
extern void test_utils_sort_int_pairs_already_sorted(void);
extern void test_utils_sort_int_pairs_single_element(void);

/* evaluation */
extern void test_evaluation_load_references_valid(void);
extern void test_evaluation_load_references_missing_file(void);
extern void test_evaluation_load_references_empty(void);
extern void test_evaluation_load_references_null_args(void);
extern void test_evaluation_load_references_invalid_date(void);
extern void test_evaluation_evaluate_no_reference(void);
extern void test_evaluation_evaluate_with_reference(void);
extern void test_evaluation_evaluate_null_args(void);
extern void test_evaluation_evaluate_wrap_midnight_error(void);
extern void test_evaluation_print_report_no_crash(void);
extern void test_evaluation_write_report_no_path(void);
extern void test_evaluation_write_report_null_args(void);
extern void test_evaluation_evaluate_only_high_tide(void);
extern void test_evaluation_evaluate_only_low_tide(void);
extern void test_evaluation_print_report_with_and_without_ref(void);
extern void test_evaluation_write_report_csv(void);
extern void test_evaluation_write_report_zero_count(void);

/* html_report */
extern void test_html_report_generate_success(void);
extern void test_html_report_generate_null_date(void);
extern void test_html_report_generate_null_tides(void);
extern void test_html_report_generate_null_path(void);
extern void test_html_report_generate_contains_input_data(void);
extern void test_html_report_generate_invalid_path(void);

/* html_template */
extern void test_html_template_render_success(void);
extern void test_html_template_render_null_args(void);
extern void test_html_template_render_contains_data(void);

/* integration */
extern void test_integration_full_pipeline(void);
extern void test_integration_cli_end_to_end(void);

#endif
