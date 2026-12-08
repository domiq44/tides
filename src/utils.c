/*
 * utils.c
 * Rôle : implémentation des utilitaires partages entre modules.
 */

#include "utils.h"
#include "constants.h"
#include <math.h>
#include <stdio.h>

void sort_int_pairs(int* keys, int* values, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (keys[j] > keys[j + 1]) {
                int tmp_key = keys[j];
                keys[j] = keys[j + 1];
                keys[j + 1] = tmp_key;
                int tmp_val = values[j];
                values[j] = values[j + 1];
                values[j + 1] = tmp_val;
            }
        }
    }
}

/* Génère le tableau JSON des points du graphique de marée (48 points, toutes les 30 min,
   interpolation cosinus entre événements). Retourne le nombre de caractères écrits,
   ou -1 en cas d'erreur (buffer trop petit). */
int tide_data_js(const int* evt_min, const int* evt_height, int n, char* buf, size_t buf_size) {
    size_t pos = 0;
    int written = snprintf(buf + pos, buf_size - pos, "[");
    if (written < 0 || (size_t)written >= buf_size - pos) {
        return -1;
    }
    pos += (size_t)written;

    for (int i = 0; i < 48; i++) {
        int t = i * 30; /* minutes depuis minuit */
        int prev_idx = -1;
        int next_idx = -1;
        for (int j = 0; j < n; j++) {
            if (evt_min[j] <= t) {
                prev_idx = j;
            }
            if (evt_min[j] > t && next_idx == -1) {
                next_idx = j;
            }
        }
        if (prev_idx == -1) {
            prev_idx = n - 1; /* wrap : utiliser le dernier */
        }
        if (next_idx == -1) {
            next_idx = 0; /* wrap : utiliser le premier (jour suivant) */
        }

        double height;
        if (prev_idx == next_idx) {
            height = (double)evt_height[prev_idx];
        } else {
            int t_prev = evt_min[prev_idx];
            int t_next = evt_min[next_idx];
            if (t_next <= t_prev) {
                t_next += 1440; /* wrap */
            }
            int t_adj = (t < t_prev) ? t + 1440 : t;
            double ratio = (double)(t_adj - t_prev) / (double)(t_next - t_prev);
            double h_prev = (double)evt_height[prev_idx];
            double h_next = (double)evt_height[next_idx];
            height = h_prev + (h_next - h_prev) * (0.5 - 0.5 * cos(M_PI * ratio));
        }

        char hour_str[8];
        snprintf(hour_str, sizeof(hour_str), "%02d:%02d", t / 60, t % 60);

        written =
            snprintf(buf + pos, buf_size - pos, "%s{\"x\":\"%s\",\"y\":%.3f}", (i == 0) ? "" : ",", hour_str, height);
        if (written < 0 || (size_t)written >= buf_size - pos) {
            return -1;
        }
        pos += (size_t)written;
    }

    written = snprintf(buf + pos, buf_size - pos, "]");
    if (written < 0 || (size_t)written >= buf_size - pos) {
        return -1;
    }
    pos += (size_t)written;

    return (int)pos;
}
