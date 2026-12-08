/*
 * evaluation.c
 * Rôle : chargement de références depuis un fichier CSV
 *        (date,nom_lieu,heure_mh1,heure_bm1), comparaison calcul vs
 *        référence avec gestion du passage minuit, rapport texte et
 *        export CSV des écarts.
 */

#include "evaluation.h"
#include "date.h"
#include "location.h"
#include "tide.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 256
#define MAX_REFS 1024

static int hhmm_to_minutes(const char* s) {
    if (s == NULL || *s == '\0') {
        return -1;
    }
    size_t len = strlen(s);
    if (len != 4) {
        return -1;
    }
    for (size_t i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
    }
    int h = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[2] - '0') * 10 + (s[3] - '0');
    if (h > 23 || m > 59) {
        return -1;
    }
    return h * 60 + m;
}

static int minutes_to_hhmm(int total_minutes, char* buf, size_t len) {
    int h = (total_minutes / 60) % 24;
    int m = total_minutes % 60;
    return snprintf(buf, len, "%02d:%02d", h, m);
}

int evaluation_load_references(const char* path, ReferenceTide** out_refs) {
    if (path == NULL || out_refs == NULL) {
        return -1;
    }
    FILE* f = fopen(path, "r");
    if (f == NULL) {
        return -1;
    }

    ReferenceTide* refs = calloc(MAX_REFS, sizeof(ReferenceTide));
    if (refs == NULL) {
        fclose(f);
        return -1;
    }

    char line[MAX_LINE];
    int count = 0;
    int first_line = 1;

    while (fgets(line, sizeof(line), f) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            continue;
        }
        if (first_line) {
            first_line = 0;
            if (strncmp(line, "date", 4) == 0) {
                continue;
            }
        }

        if (count >= MAX_REFS) {
            break;
        }

        char date_str[16] = {0};
        char name[64] = {0};
        char ht[16] = {0};
        char lt[16] = {0};

        char* p = line;
        char* fields[4] = {date_str, name, ht, lt};
        const size_t sizes[4] = {sizeof(date_str), sizeof(name), sizeof(ht), sizeof(lt)};

        for (int i = 0; i < 4; i++) {
            char* comma = strchr(p, ',');
            size_t copy_len;
            if (comma != NULL) {
                copy_len = (size_t)(comma - p);
            } else {
                copy_len = strlen(p);
            }
            if (copy_len >= sizes[i]) {
                copy_len = sizes[i] - 1;
            }
            memcpy(fields[i], p, copy_len);
            fields[i][copy_len] = '\0';
            if (comma != NULL) {
                p = comma + 1;
            } else {
                p = p + copy_len;
            }
        }

        Date d;
        if (date_parse(date_str, &d) != 0) {
            continue;
        }

        const Location* loc = location_find_by_name(name);
        if (loc == NULL) {
            continue;
        }

        refs[count].date = d;
        refs[count].location = loc;
        int ht_min = hhmm_to_minutes(ht);
        if (ht_min >= 0) {
            refs[count].reference_high_tide_1_minutes = ht_min;
            refs[count].has_reference_high_tide_1 = 1;
        } else {
            refs[count].has_reference_high_tide_1 = 0;
        }
        int lt_min = hhmm_to_minutes(lt);
        if (lt_min >= 0) {
            refs[count].reference_low_tide_1_minutes = lt_min;
            refs[count].has_reference_low_tide_1 = 1;
        } else {
            refs[count].has_reference_low_tide_1 = 0;
        }
        count++;
    }

    fclose(f);
    *out_refs = refs;
    return count;
}

void evaluation_evaluate(const ReferenceTide* ref, EvaluationResult* out) {
    if (ref == NULL || out == NULL) {
        return;
    }
    memset(out, 0, sizeof(*out));
    out->ref = ref;
    tide_compute(&ref->date, ref->location, &out->computed);

    if (ref->has_reference_high_tide_1) {
        int computed_min = out->computed.high_tide_1.hour * 60 + out->computed.high_tide_1.minute;
        int diff = computed_min - ref->reference_high_tide_1_minutes;
        if (diff < 0)
            diff = -diff;
        if (diff > 720)
            diff = 1440 - diff;
        out->error_high_tide_1_minutes = diff;
        out->has_high_tide_1 = 1;
    }
    if (ref->has_reference_low_tide_1) {
        int computed_min = out->computed.low_tide_1.hour * 60 + out->computed.low_tide_1.minute;
        int diff = computed_min - ref->reference_low_tide_1_minutes;
        if (diff < 0)
            diff = -diff;
        if (diff > 720)
            diff = 1440 - diff;
        out->error_low_tide_1_minutes = diff;
        out->has_low_tide_1 = 1;
    }
}

void evaluation_free_references(ReferenceTide* refs) { free(refs); }

static void print_time(int total_minutes, char* buf, size_t len) { minutes_to_hhmm(total_minutes, buf, len); }

void evaluation_print_report(const EvaluationResult* results, int count) {
    if (results == NULL || count <= 0) {
        printf("Aucun résultat d'évaluation.\n");
        return;
    }

    int high_count = 0;
    long high_total = 0;
    int high_max = 0;
    int low_count = 0;
    long low_total = 0;
    int low_max = 0;

    printf("\n=== Rapport de précision des marées ===\n");
    printf("%-12s %-10s %-12s %-12s %-12s %-12s\n", "Date", "Lieu", "MH1 calculé", "MH1 ref", "Écart MH1", "Écart BM1");
    printf("%-12s %-10s %-12s %-12s %-12s %-12s\n", "------------", "----------", "------------", "------------",
           "------------", "------------");

    for (int i = 0; i < count; i++) {
        const EvaluationResult* r = &results[i];
        char date_buf[16];
        snprintf(date_buf, sizeof(date_buf), "%04d-%02d-%02d", r->ref->date.year, r->ref->date.month, r->ref->date.day);

        char ht_calc[8] = "-", ht_ref[8] = "-", err_ht[8] = "-", err_lt[8] = "-";

        if (r->has_high_tide_1) {
            print_time(r->computed.high_tide_1.hour * 60 + r->computed.high_tide_1.minute, ht_calc, sizeof(ht_calc));
            if (r->ref->has_reference_high_tide_1) {
                print_time(r->ref->reference_high_tide_1_minutes, ht_ref, sizeof(ht_ref));
                snprintf(err_ht, sizeof(err_ht), "%d min", r->error_high_tide_1_minutes);
                high_count++;
                high_total += r->error_high_tide_1_minutes;
                if (r->error_high_tide_1_minutes > high_max)
                    high_max = r->error_high_tide_1_minutes;
            }
        }
        if (r->has_low_tide_1 && r->ref->has_reference_low_tide_1) {
            snprintf(err_lt, sizeof(err_lt), "%d min", r->error_low_tide_1_minutes);
            low_count++;
            low_total += r->error_low_tide_1_minutes;
            if (r->error_low_tide_1_minutes > low_max)
                low_max = r->error_low_tide_1_minutes;
        }

        printf("%-12s %-10s %-12s %-12s %-12s %-12s\n", date_buf, r->ref->location->name, ht_calc, ht_ref, err_ht,
               err_lt);
    }

    printf("\n--- Synthèse ---\n");
    if (high_count > 0) {
        printf("Marée haute 1 : %d entrées, écart moyen %.1f min, écart max %d min\n", high_count,
               (double)high_total / high_count, high_max);
    }
    if (low_count > 0) {
        printf("Marée basse 1 : %d entrées, écart moyen %.1f min, écart max %d min\n", low_count,
               (double)low_total / low_count, low_max);
    }
    printf("========================================\n\n");
}

void evaluation_write_report(const char* path, const EvaluationResult* results, int count) {
    if (path == NULL || results == NULL || count <= 0) {
        return;
    }
    FILE* f = fopen(path, "w");
    if (f == NULL) {
        return;
    }

    fprintf(f, "Date,Lieu,MH1_calcule,MH1_reference,Ecart_MH1_min,BM1_reference,Ecart_BM1_min\n");
    for (int i = 0; i < count; i++) {
        const EvaluationResult* r = &results[i];
        fprintf(f, "%04d-%02d-%02d,%s,", r->ref->date.year, r->ref->date.month, r->ref->date.day,
                r->ref->location->name);
        int ht_calc = r->computed.high_tide_1.hour * 60 + r->computed.high_tide_1.minute;
        fprintf(f, "%02d:%02d,", ht_calc / 60, ht_calc % 60);
        if (r->ref->has_reference_high_tide_1) {
            fprintf(f, "%02d:%02d,%d,", r->ref->reference_high_tide_1_minutes / 60,
                    r->ref->reference_high_tide_1_minutes % 60, r->error_high_tide_1_minutes);
        } else {
            fprintf(f, "-,-,");
        }
        if (r->ref->has_reference_low_tide_1) {
            fprintf(f, "%02d:%02d,%d\n", r->ref->reference_low_tide_1_minutes / 60,
                    r->ref->reference_low_tide_1_minutes % 60, r->error_low_tide_1_minutes);
        } else {
            fprintf(f, "-,-\n");
        }
    }
    fclose(f);
}
