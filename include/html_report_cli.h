/*
 * html_report_cli.h
 * Rôle : déclaration de html_report_cli_run() (point d'entrée CLI de
 *        tides_html) et html_report_cli_print_usage() (aide).
 */

#ifndef HTML_REPORT_CLI_H
#define HTML_REPORT_CLI_H

int html_report_cli_run(int argc, char** argv);

void html_report_cli_print_usage(const char* program_name);

#endif
