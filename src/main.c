/*
 * main.c
 * Rôle : point d'entrée du programme principal tides. Délègue entièrement
 *        à tide_calculator_run() pour le parsing des arguments et
 *        l'affichage des résultats.
 */

#include "tide_calculator.h"

int main(int argc, char** argv) { return tide_calculator_run(argc, argv); }
