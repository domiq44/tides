/*
 * tide_calculator.h
 * Rôle : déclaration de tide_calculator_run() (point d'entrée CLI du
 *        programme principal) et tide_calculator_print_usage() (aide).
 */

#ifndef TIDE_CALCULATOR_H
#define TIDE_CALCULATOR_H

/* Computes and prints tide times for the given date string (YYYY-MM-DD)
   and optional lunitidal interval in hours. Returns 0 on success, non-zero on error. */
int tide_calculator_run(int argc, char** argv);

void tide_calculator_print_usage(const char* program_name);

#endif
