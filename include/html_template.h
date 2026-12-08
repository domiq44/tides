/*
 * html_template.h
 * Rôle : déclaration du module de rendu HTML du rapport de marées.
 *        Sépare la présentation (HTML, CSS, JavaScript) du calcul
 *        des données de marée, conformément au principe de
 *        responsabilité unique (SRP).
 */

#ifndef HTML_TEMPLATE_H
#define HTML_TEMPLATE_H

#include "date.h"
#include "location.h"
#include "tide.h"

/* Données nécessaires pour rendre le rapport HTML.
   data_js est le tableau JSON des points du graphique (généré par html_report).
   mh1/bm1/mh2/bm2_minutes sont les minutes des marées hautes/basses pour
   dessiner les verticales de repère dans le graphique. */
typedef struct {
    const Date* date;
    const Location* location;
    const TideTimes* tides;
    const char* data_js;
    int mh1_minutes;
    int bm1_minutes;
    int mh2_minutes;
    int bm2_minutes;
    /* Repertoire contenant les fichiers statiques (template.html, style.css,
       chart.js). Si NULL, le repertoire par défaut "web/" est utilise. */
    const char* web_dir;
} HtmlTemplateData;

/* Génère le fichier HTML complet à partir des données fournies.
   Retourne 0 en cas de succès, -1 sinon. */
int html_template_render(const HtmlTemplateData* data, const char* path);

#endif
