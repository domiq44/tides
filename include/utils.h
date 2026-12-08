/*
 * utils.h
 * Rôle : utilitaires partagés entre modules (tri de paires d'entiers).
 */

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

/* Trie deux tableaux paralleles (cles, valeurs) par cle croissante (bulle). */
void sort_int_pairs(int* keys, int* values, int n);

/* Génère le tableau JSON des points du graphique de marée (48 points, toutes les 30 min,
   interpolation cosinus entre événements). Retourne le nombre de caractères écrits,
   ou -1 en cas d'erreur (buffer trop petit). */
int tide_data_js(const int* evt_min, const int* evt_height, int n, char* buf, size_t buf_size);

#endif
