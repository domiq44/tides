/*
 * evaluation_main.c
 * Rôle : point d'entrée minimal de tides_eval. Délègue à
 *        evaluation_cli_run().
 */

#include "evaluation_cli.h"

int main(int argc, char** argv) { return evaluation_cli_run(argc, argv); }
