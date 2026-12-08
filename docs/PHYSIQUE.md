# Physique employée pour le calcul des marées

⚠️  **AVERTISSEMENT** : ce document décrit un modèle d'équilibre statique
simplifié. Les résultats peuvent présenter des écarts de plusieurs heures
par rapport à la réalité. **Ne pas utiliser pour la navigation.**

Ce document décrit, de manière détaillée, le modèle physique simplifié
utilisé par le programme pour estimer l'heure des marées. Il présente les
formules physiques et mathématiques sous-jacentes, ainsi que les limites
de l'approximation retenue.

## 1. Origine physique des marées

Les marées résultent de l'attraction gravitationnelle de la Lune et, dans
une moindre mesure, du Soleil sur les océans de la Terre.

### 1.1 Loi de Newton de la gravitation universelle

La force d'attraction entre deux masses ponctuelles $M_1$ et $M_2$
separées par une distance $r$ est :

$$F = G \cdot \frac{M_1 \cdot M_2}{r^2}$$

avec :

- $G = 6,67430 \times 10^{-11} \mathrm{m^3 \cdot kg^{-1} \cdot s^{-2}}$
  constante de gravitation universelle,
- $M_1$ masse de la Terre ($5,972 \times 10^{24} \mathrm{kg}$),
- $M_2$ masse de la Lune ($7,348 \times 10^{22} \mathrm{kg}$),
- $r$ distance entre les centres de masse ($\approx 384\,400 \mathrm{km}$).

### 1.2 Force de marée (force différentielle)

La force de marée ne provient pas de la force gravitationnelle elle-meme,
mais de sa variation spatiale sur le volume terrestre. C'est une force
diferencielle : la Lune attire plus fortement le cote de la Terre qui lui
est le plus proche que le cote oppose.

Soit $R_T$ le rayon terrestre et $d$ la distance Terre-Lune. L'acceleration
de marée a la surface, dans la direction Terre-Lune, est approximativement :

$$a_{marée} \approx 2 \cdot G \cdot M_{Lune} \cdot \frac{R_T}{d^3}$$

Cette expression montre que l'effet de marée varie en $1/d^3$ (et non en
$1/d^2$ comme la force de gravitation), ce qui rend la Lune, malgre sa
masse plus faible que celle du Soleil, l'acteur dominant des marées
terrestres.

Le rapport entre l'effet lunaire et l'effet solaire est d'environ
$2,2 : 1$.

### 1.3 Potentiel de marée

Formellement, le potentiel de marée $U$ au point de la Terre est l'oppose
du potentiel gravitationnel perturbateur. Dans la theorie de l'equilibre,
la hauteur de marée d'equilibre $h_{eq}$ est proportionnelle au potentiel
de marée :

$$h_{eq} = \frac{U}{g}$$

avec $g$ l'acceleration de la pesanteur a la surface ($\approx 9,81
\mathrm{m \cdot s^{-2}}$).

Le potentiel de marée lunaire se developpe en series harmoniques. Le
constituant principal est le constituant semi-diurne lunaire principal,
denomme $M_2$, dont la periode est d'environ 12 heures 25 minutes.

## 2. Transit lunaire et jour lunaire

### 2.1 Definition du transit lunaire

Le transit lunaire (ou culmination lunaire) est l'instant ou la Lune est
situee sur le meridien local d'un observateur, c'est-a-dire a son point le
plus haut dans le ciel (ou le plus bas pour le transit inferieur). C'est le
moment de reference auquel est correlee la marée haute.

### 2.2 Jour lunaire (jour marégraphique)

La Terre effectue une rotation complete sur elle-meme en 24 heures (jour
solaire moyen). Pendant ce temps, la Lune avance sur son orbite autour de
la Terre. Par consequent, un lieu donne doit tourner un peu plus que 360
degrees pour retrouver la Lune sur son meridien.

L'intervalle entre deux transits lunaires consecutifs est appele jour
lunaire ou jour maregraphique :

$$T_{lunaire} \approx 24\mathrm{h}\,50\mathrm{min}\,28\mathrm{s}$$
$$\approx 1490,47 \mathrm{min}$$

Le decalage quotidien du transit par rapport au jour solaire est donc :

$$\Delta t = T_{lunaire} - 24\mathrm{h}$$
$$\approx 50\mathrm{min}\,28\mathrm{s} \approx 50,47 \mathrm{min}$$

Ce decalage explique pourquoi les heures de marée retardent d'environ
50 minutes chaque jour pour un lieu donne.

### 2.3 Formule du transit lunaire

Le programme calcule le transit lunaire a partir d'une date de reference
(1970-01-01 a 12:00) et du decalage quotidien :

$$T_{transit}(d) = \left( T_0 + \Delta t \cdot d \right) \bmod 1440$$

avec :

- $d$ : nombre de jours entiers ecoules depuis 1970-01-01,
- $T_0 = 720 \mathrm{min}$ (12:00, transit de reference),
- $\Delta t = 50,467 \mathrm{min}$,
- $1440 \mathrm{min}$ : minutes dans un jour solaire,
- $\bmod 1440$ : ramene l'heure dans l'intervalle $[0, 1440) \mathrm{min}$
  (soit $[00{:}00, 24{:}00)$).

## 3. Intervalle lunitidal

### 3.1 Definition

L'intervalle lunitidal (ou intervalle de marée) $I_L$ est le temps qui
s'ecoule entre le transit lunaire et la survenue de la marée haute pour un
lieu donne. Il n'est pas universel : il depend de la bathymétrie locale,
de la geometrie du littoral, des baies, des estuaires, des resonances des
masses d'eau et de la latitude.

Il s'exprime en heures et varie typiquement entre 0 et 12 heures.

### 3.2 Heure de la premiere marée haute

Soit $T_{transit}$ l'heure du transit en minutes après minuit et $I_L$
l'intervalle lunitidal en minutes. L'heure de la première marée haute
$H_1$ est :

$$H_1 = (T_{transit} + I_L) \bmod 1440$$

Le programme utilise l'intervalle lunitidal par défaut associe à chaque
station de marée (module `location`).

## 4. Marées basses et second cycle : superposition M2 + S2

### 4.1 Principe de superposition harmonique

Dans la realite, la hauteur de marée est la somme des constituants harmoniques
principaux : le constituant lunaire semi-diurne principal ($M_2$, periode
~12h25m) et le constituant solaire semi-diurne principal ($S_2$, periode
exactement 12h). Le programme utilise cette superposition :

$$h(t) = A_{M2} \cdot \cos\left(\frac{2\pi (t - H_{M2})}{T_{M2}}\right) + A_{S2} \cdot \cos\left(\frac{2\pi (t - H_{S2})}{T_{S2}}\right)$$

avec :

- $t$ : temps en minutes depuis minuit,
- $H_{M2}$ : heure de marée haute du constituant lunaire (transit lunaire + intervalle lunitidal),
- $H_{S2}$ : heure de marée haute du constituant solaire (transit solaire = midi solaire moyen),
- $T_{M2} \approx 745,23$ min (periode lunaire),
- $T_{S2} = 720$ min (periode solaire),
- $A_{M2} = 1$ (amplitude de reference lunaire),
- $A_{S2} = k \cdot A_{M2}$ avec $k$ le facteur d'amplitude solaire (0 à 0,46).

### 4.2 Facteur d'amplitude solaire

Le facteur $k$ depend de l'age de la Lune :

$$k = 0,46 \cdot \frac{1 + \cos\left(\frac{4\pi \cdot \text{age}}{29,53}\right)}{2}$$

- $k \approx 0,46$ en vive-eau (nouvelle lune ou pleine lune : Soleil et Lune alignes),
- $k \approx 0$ en morte-eau (premier ou dernier quartier : quadrature).

### 4.3 Recherche des extremites

Le programme echantillonne la fonction $h(t)$ sur 48 heures (toutes les minutes)
et detecte les extremites locales (maxima = marées hautes, minima = marées
basses). Les deux plus hautes et les deux plus basses marées dans l'intervalle
[00:00, 24:00) sont retenues comme marées du jour.

### 4.4 Coefficient de marée

Le coefficient reste calcule a partir de l'age de la Lune, comme avant, mais
reflete maintenant mieux la vive-eau / morte-eau grace a la prise en compte
du facteur solaire dans le calcul des heures.

## 5. Algorithme mis en œuvre dans le programme

Pour une date donnee et un lieu donne, le programme effectue les etapes
suivantes :

1. Calcul du nombre de jours $d$ depuis l'epoque 1970-01-01.
2. Calcul du transit lunaire :
   $$T_{transit\_lunar} = (720 + 50,467 \cdot d) \bmod 1440$$
3. Calcul du transit solaire (midi solaire moyen, avec equation du temps) :
   $$T_{transit\_solar} = (720 + EoT(d)) \bmod 1440$$
4. Recuperation de l'intervalle lunitidal $I_L$ du lieu (en minutes).
5. Heure de marée haute lunaire : $H_{M2} = (T_{transit\_lunar} + I_L) \bmod 1440$.
6. Heure de marée haute solaire : $H_{S2} = T_{transit\_solar}$.
7. Calcul du facteur d'amplitude solaire $k$ a partir de l'age de la Lune.
8. Echantillonnage de la hauteur $h(t)$ sur 48h (toutes les minutes) par
   superposition $M_2 + k \cdot S_2$.
9. Detection des extremites locales (maxima et minima) dans [00:00, 24:00).
10. Retention des 2 plus hautes et 2 plus basses marées, triees par heure.
11. Conversion de chaque total de minutes en paire (heure, minute).
12. Calcul du coefficient de marée a partir de l'age de la Lune.

## 6. Limites du modele

Ce modele est une approximation de l'equilibre statique. Il prend maintenant
en compte :

- Le constituant lunaire $M_2$ (periode ~12h25m),
- Le constituant solaire $S_2$ (periode 12h exacte) avec facteur d'amplitude
  variable selon l'age de la Lune (vive-eau / morte-eau).

Il ne prend pas en compte :

### 6.1 Constituants harmoniques mineurs

D'autres constituants (K1, O1, P1, etc.) non modes, qui peuvent influencer
les marées dans certaines regions.

### 6.2 Variations de l'intervalle lunitidal

Dans la realite, l'intervalle lunitidal varie au cours du cycle lunaire
(age de la marée) et selon la declinaison lunaire. Le programme utilise
une valeur fixe par lieu.

### 6.3 Effets locaux et hydrodynamiques

- Bathymetrie locale et geometrie des cotes,
- Resonances des baies et estuaires,
- Friction sur les fonds marins,
- Effets meteorologiques (pression atmosphérique, vent, surcote),
- Courbes marines et circulation oceanique.

Ces effets peuvent decaler l'heure de la marée de plusieurs heures par
rapport au modele d'equilibre.

### 6.4 Precision

Le modele donne une heure de reference approximative. L'erreur peut
atteindre plusieurs heures selon le lieu et la periode. Il ne doit pas etre
utilise pour la navigation. Pour des valeurs fiables, se référer aux
tables officielles (SHOM pour la France, NOAA pour les Etats-Unis, etc.)
et utiliser le module d'evaluation pour comparer.

## 8. Cas extrêmes : dissymétrie vs symétrie

Pour illustrer l'effet de la superposition $M_2 + k \cdot S_2$, deux dates
représentatives à Brest (lieu par défaut, intervalle lunitidal 2,5 h) ont
été sélectionnées :

### 8.1 Dissymétrie maximale : 2024-07-17 (morte-eau, coefficient 33)

Les constituants $M_2$ (lunaire, ~12h25m) et $S_2$ (solaire, 12h) sont en
quadrature. Le facteur d'amplitude solaire $k \approx 0$, et le déphasage
entre les deux cycles crée une forte inégalité diurne :

| Événement | Heure calculée |
|-----------|----------------|
| Marée haute 1 | 07:06 |
| Marée basse 1 | 00:50 |
| Marée haute 2 | 18:33 |
| Marée basse 2 | 12:16 |
| Coefficient | 33 |

- Écart MH1 → MH2 : **11h27** (au lieu de ~12h25) → dissymétrie de ~58 min
- Écart BM1 → BM2 : **11h26** → dissymétrie de ~59 min

Le graphique associé montre deux cycles clairement dissymétriques. La
marée haute de l'après-midi (18:33) survient bien plus tôt que ce qu'une
période parfaitement régulière de ~12h25m ne le prédirait.

![Rapport de marées - Dissymétrie (2024-07-17)](screenshots/tides_asymmetry_2024-07-17.png)

Génération du rapport :
```bash
./build/tides_html 2024-07-17 Brest marées_dissymétrie_2024-07-17.html
```

### 8.2 Symétrie quasi parfaite : 2024-11-01 (vive-eau, coefficient 120)

Les constituants $M_2$ et $S_2$ sont en phase (nouvelle lune). Le facteur
d'amplitude solaire $k \approx 0,46$, et les deux constituants s'additionnent
constructivement, produisant deux cycles quasi identiques :

| Événement | Heure calculée |
|-----------|----------------|
| Marée haute 1 | 00:04 |
| Marée basse 1 | 06:12 |
| Marée haute 2 | 12:21 |
| Marée basse 2 | 18:29 |
| Coefficient | 120 |

- Écart MH1 → MH2 : **12h17** (très proche de ~12h25)
- Écart BM1 → BM2 : **12h17** (très proche de ~12h25)

Le graphique associé montre deux cycles quasi identiques, symétriques par
rapport à midi.

![Rapport de marées - Symétrie (2024-11-01)](screenshots/tides_symmetry_2024-11-01.png)

Génération du rapport :
```bash
./build/tides_html 2024-11-01 Brest marées_symétrie_2024-11-01.html
```

### 8.3 Interprétation physique

| Aspect | Morte-eau (2024-07-17) | Vive-eau (2024-11-01) |
|--------|------------------------|-----------------------|
| Phase lunaire | Dernier quartier (quadrature) | Nouvelle lune (alignement) |
| Facteur solaire $k$ | $\approx 0$ | $\approx 0,46$ |
| Interaction $M_2 + k \cdot S_2$ | Opposition (annulation partielle) | Renforcement constructif |
| Coefficient | 33 (faible) | 120 (fort) |
| Symétrie diurne | Forte inégalité (~11h27) | Quasi parfaite (~12h17) |

En morte-eau, l'influence solaire s'oppose à l'influence lunaire, créant un
déphasage qui déforme la courbe de marée et inégale les deux cycles de la
journée. En vive-eau, les deux influences s'ajoutent, produisant une
superposition harmonieuse avec deux cycles quasi identiques.

## 9. References physiques

- Traitement de l'equilibre des marées : théorie de l'equilibre statique
  (Pierre-Simon Laplace).
- Constituants harmoniques : developpement de Doodson (constituants
  $M_2$, $S_2$, $K_1$, $O_1$, etc.).
- Donnees astronomiques : Almanach nautique, ephemerides lunaires.
- Donnees de marée de reference : SHOM (France), NOAA (Etats-Unis),
  BODC (Royaume-Uni).

