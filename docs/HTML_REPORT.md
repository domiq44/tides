# Rapport HTML

⚠️  **AVERTISSEMENT IMPORTANT** : ce programme utilise un modèle
d'équilibre statique simplifié. Les heures de marée affichées peuvent
présenter des écarts de plusieurs heures par rapport à la réalité.
**Ne pas utiliser pour la navigation.** Consultez les tables officielles
(SHOM pour la France, NOAA pour les États-Unis, BODC pour le
Royaume-Uni).

Le module `html_report` génère une page HTML contenant les données
d'entrée, les données de sortie et un graphique de la marée sur la
journée.

## Utilisation

### Compilation

```bash
make
```

L'exécutable se trouve dans `build/tides_html`.

### Lancement

```bash
./build/tides_html YYYY-MM-DD [lieu | intervalle] [fichier_sortie.html]
```

- `YYYY-MM-DD` : date pour laquelle calculer les marées (obligatoire).
- `lieu` : station de marée (Brest, Cherbourg, Le Havre, Marseille).
- `intervalle` : intervalle lunitidal en heures (optionnel).
- `fichier_sortie.html` : chemin du fichier HTML de sortie
  (défaut : `tide_report.html`).

### Exemples

```bash
./build/tides_html 2024-01-15 Brest
./build/tides_html 2024-01-15 Marseille rapport.html
./build/tides_html 2024-01-15 2.5 output.html
```

### Contenu de la page

La page HTML générée contient :

1. **Données d'entrée** : date, lieu, intervalle lunitidal.
2. **Données de sortie** : heures des quatre marées (haute 1, basse 1,
   haute 2, basse 2).
3. **Graphique** : courbe de la marée sur la journée (0h à 24h), tracée
   par interpolation sinusoidale entre les points de marée haute et
   basse. Utilise Chart.js (chargé depuis un CDN).

### Affichage

Ouvrez le fichier HTML généré dans un navigateur web pour visualiser
les données et le graphique.

## API

```c
int html_report_generate(const Date* date, const Location* location,
                        const TideTimes* tides, const char* path);
```

- `date` : date pour laquelle générer le rapport.
- `location` : lieu (station de marée).
- `tides` : données de marée calculées.
- `path` : chemin du fichier HTML de sortie.
- Retourne 0 en cas de succès, -1 en cas d'erreur.

## Graphique

La courbe de marée est générée par interpolation sinusoidale entre les
points de marée haute (hauteur relative = 1) et basse (hauteur relative
= 0). Les points sont calculés toutes les 30 minutes sur la journée.

Le graphique utilise Chart.js (version récente) chargée depuis un CDN.
Aucune dépendance locale n'est requise.
