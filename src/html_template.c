/*
 * html_template.c
 * Rôle : rendu du rapport HTML en assemblant des fichiers statiques
 *        (web/template.html, web/style.css, web/chart.js) avec les
 *        données de marée. Ce module ne contient que de la
 *        présentation ; le calcul des données de marée est du
 *        ressort de html_report.
 */

#include "html_template.h"
#include "date.h"
#include "location.h"
#include "tide.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 65536

/* Lit l'intégralité d'un fichier dans un buffer alloué dynamiquement.
   Retourne le buffer (à libérer par l'appelant) ou NULL en cas d'erreur.
   *out_size reçoit la taille du contenu (sans le \0 terminal). */
static char* read_file(const char* path, size_t* out_size) {
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        return NULL;
    }
    char* buf = (char*)malloc(MAX_FILE_SIZE + 1);
    if (buf == NULL) {
        fclose(f);
        return NULL;
    }
    size_t len = fread(buf, 1, MAX_FILE_SIZE, f);
    fclose(f);
    buf[len] = '\0';
    if (out_size != NULL) {
        *out_size = len;
    }
    return buf;
}

/* Remplace toutes les occurrences de marker par replacement dans buf.
   Le buffer doit être assez grand. Retourne la nouvelle longueur. */
static size_t replace_marker(char* buf, size_t buf_size, const char* marker, const char* replacement) {
    size_t marker_len = strlen(marker);
    size_t repl_len = strlen(replacement);
    char* pos = buf;
    size_t total_len = strlen(buf);

    while ((pos = strstr(pos, marker)) != NULL) {
        size_t tail_len = strlen(pos + marker_len);
        size_t new_len = total_len - marker_len + repl_len;
        if (new_len >= buf_size) {
            return total_len; /* pas assez de place */
        }
        memmove(pos + repl_len, pos + marker_len, tail_len + 1);
        memcpy(pos, replacement, repl_len); /* NOLINT(bugprone-not-null-terminated-result) */
        total_len = new_len;
        pos += repl_len;
    }
    return total_len;
}

int html_template_render(const HtmlTemplateData* data, const char* path) {
    if (data == NULL || data->date == NULL || data->location == NULL || data->tides == NULL || data->data_js == NULL ||
        path == NULL) {
        return -1;
    }

    const Date* date = data->date;
    const Location* loc = data->location;
    const TideTimes* tides = data->tides;
    const char* data_js = data->data_js;
    const char* web_dir = (data->web_dir != NULL) ? data->web_dir : "web";

    /* Lire les fichiers statiques */
    char template_path[512];
    char css_path[512];
    char js_path[512];
    snprintf(template_path, sizeof(template_path), "%s/template.html", web_dir);
    snprintf(css_path, sizeof(css_path), "%s/style.css", web_dir);
    snprintf(js_path, sizeof(js_path), "%s/chart.js", web_dir);

    char* tmpl = read_file(template_path, NULL);
    char* css = read_file(css_path, NULL);
    char* js = read_file(js_path, NULL);
    if (tmpl == NULL || css == NULL || js == NULL) {
        free(tmpl);
        free(css);
        free(js);
        return -1;
    }

    /* Préparer les valeurs de remplacement */
    char title_buf[64];
    snprintf(title_buf, sizeof(title_buf), "Rapport de marées - %04d-%02d-%02d", date->year, date->month, date->day);

    char date_buf[16];
    snprintf(date_buf, sizeof(date_buf), "%04d-%02d-%02d", date->year, date->month, date->day);

    char intervalle_buf[16];
    snprintf(intervalle_buf, sizeof(intervalle_buf), "%.2f", loc->default_lunitidal_interval_hours);

    char h1_buf[6], b1_buf[6], h2_buf[6], b2_buf[6];
    snprintf(h1_buf, sizeof(h1_buf), "%02d:%02d", tides->high_tide_1.hour, tides->high_tide_1.minute);
    snprintf(b1_buf, sizeof(b1_buf), "%02d:%02d", tides->low_tide_1.hour, tides->low_tide_1.minute);
    snprintf(h2_buf, sizeof(h2_buf), "%02d:%02d", tides->high_tide_2.hour, tides->high_tide_2.minute);
    snprintf(b2_buf, sizeof(b2_buf), "%02d:%02d", tides->low_tide_2.hour, tides->low_tide_2.minute);

    char coeff_buf[8];
    snprintf(coeff_buf, sizeof(coeff_buf), "%d", tides->coefficient);

    char chart_title_buf[128];
    snprintf(chart_title_buf, sizeof(chart_title_buf), "Courbe de marée - %04d-%02d-%02d (%s) - Coeff: %d", date->year,
             date->month, date->day, loc->name, tides->coefficient);

    char mh1_min_buf[8], bm1_min_buf[8], mh2_min_buf[8], bm2_min_buf[8];
    snprintf(mh1_min_buf, sizeof(mh1_min_buf), "%d", data->mh1_minutes);
    snprintf(bm1_min_buf, sizeof(bm1_min_buf), "%d", data->bm1_minutes);
    snprintf(mh2_min_buf, sizeof(mh2_min_buf), "%d", data->mh2_minutes);
    snprintf(bm2_min_buf, sizeof(bm2_min_buf), "%d", data->bm2_minutes);

    /* Remplacer dans le JS : {{TIDE_DATA}}, {{CHART_TITLE}}, minutes événements */
    replace_marker(js, MAX_FILE_SIZE, "{{TIDE_DATA}}", data_js);
    replace_marker(js, MAX_FILE_SIZE, "{{CHART_TITLE}}", chart_title_buf);
    replace_marker(js, MAX_FILE_SIZE, "{{MH1_MINUTES}}", mh1_min_buf);
    replace_marker(js, MAX_FILE_SIZE, "{{BM1_MINUTES}}", bm1_min_buf);
    replace_marker(js, MAX_FILE_SIZE, "{{MH2_MINUTES}}", mh2_min_buf);
    replace_marker(js, MAX_FILE_SIZE, "{{BM2_MINUTES}}", bm2_min_buf);

    /* Remplacer dans le template HTML */
    replace_marker(tmpl, MAX_FILE_SIZE, "{{TITLE}}", title_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{CSS_CONTENT}}", css);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{JS_CONTENT}}", js);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{DATE_INPUT}}", date_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{LIEU}}", loc->name);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{INTERVALLE}}", intervalle_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{HAUTE_1}}", h1_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{BASSE_1}}", b1_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{HAUTE_2}}", h2_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{BASSE_2}}", b2_buf);
    replace_marker(tmpl, MAX_FILE_SIZE, "{{COEFFICIENT}}", coeff_buf);

    /* Écrire le résultat */
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        free(tmpl);
        free(css);
        free(js);
        return -1;
    }
    fputs(tmpl, f);
    fclose(f);

    free(tmpl);
    free(css);
    free(js);
    return 0;
}
