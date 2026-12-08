/*
 * html_report_main.c
 * Rôle : point d'entrée minimal de tides_html. Délègue à
 *        html_report_cli_run().
 */

#include "html_report_cli.h"

int main(int argc, char** argv) { return html_report_cli_run(argc, argv); }
