/*
 * html_report.c
 * Rôle : préparation des données de marée et délégation du rendu HTML
 *        au module html_template. Calcule les heures de marée en
 *        minutes, trie les événements, génère le tableau JSON des
 *        points du graphique (interpolation sinusoïdale, 48 points)
 *        et appelle html_template_render pour écrire le fichier.
 */

#include "html_report.h"
#include "date.h"
#include "html_template.h"
#include "location.h"
#include "tide.h"
#include "utils.h"

/* Convertit un TideTime en minutes depuis minuit. */
static int tide_time_to_minutes(const TideTime* t) { return t->hour * 60 + t->minute; }

int html_report_generate(const Date* date, const Location* location, const TideTimes* tides, const char* path) {
    if (date == NULL || tides == NULL || path == NULL) {
        return -1;
    }

    const Location* loc = (location != NULL) ? location : location_default();

    int h1 = tide_time_to_minutes(&tides->high_tide_1);
    int b1 = tide_time_to_minutes(&tides->low_tide_1);
    int h2 = tide_time_to_minutes(&tides->high_tide_2);
    int b2 = tide_time_to_minutes(&tides->low_tide_2);

    /* Tableau des événements de marée (minute, hauteur) */
    int evt_min[4] = {h1, b1, h2, b2};
    int evt_height[4] = {1, 0, 1, 0};
    sort_int_pairs(evt_min, evt_height, 4);

    /* Générer les points de données pour le graphique (toutes les 30 min) */
    /* On génère 48 points (0h à 23h30) */
    char data_js[8192];
    if (tide_data_js(evt_min, evt_height, 4, data_js, sizeof(data_js)) < 0) {
        return -1;
    }

    /* Déléguer le rendu HTML au module html_template */
    HtmlTemplateData tmpl = {
        .date = date,
        .location = loc,
        .tides = tides,
        .data_js = data_js,
        .mh1_minutes = h1,
        .bm1_minutes = b1,
        .mh2_minutes = h2,
        .bm2_minutes = b2,
    };
    return html_template_render(&tmpl, path);
}
