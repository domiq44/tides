/*
 * evaluation_cli.h
 * Rôle : déclaration de evaluation_cli_run() (point d'entrée CLI de
 *        tides_eval) et evaluation_cli_print_usage() (aide).
 */

#ifndef EVALUATION_CLI_H
#define EVALUATION_CLI_H

int evaluation_cli_run(int argc, char** argv);

void evaluation_cli_print_usage(const char* program_name);

#endif
