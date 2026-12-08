# Procedure qualité

Ce document décrit la procédure qualité mise en place pour le projet
tides. Elle repose sur quatre outils : **clang-format** (formatage),
**clang-tidy** (lint statique), **cppcheck** (analyse statique) et
**sanitizers** (détection d'erreurs mémoire à l'exécution).

## Cibles Makefile disponibles

| Cible | Outil | Description |
| --- | --- | --- |
| `make format` | clang-format | Applique le formatage. |
| `make format-check` | clang-format | Vérifie le formatage (sans modifier). |
| `make lint` | clang-tidy | Analyse statique du code. |
| `make cppcheck` | cppcheck | Analyse statique supplémentaire. |
| `make sanitize` | ASan + UBSan | Tests avec les sanitizers. |
| `make quality` | tous | Lance format-check, lint, cppcheck, tests, sanitize. |
| `make test` | - | Lance les 88 tests unitaires et d'intégration. |

## 1. Formatage (clang-format)

Le fichier `.clang-format` à la racine définit le style de code
(basé sur LLVM, indentation 4 espaces, pas de tabulations, accolades
attachées, limite de 120 colonnes).

### Appliquer le formatage

```bash
make format
```

### Vérifier sans modifier

```bash
make format-check
```

Si une erreur est détectée, la cible affiche un message et quitte avec
un code non-nul. Relancez alors `make format` pour corriger
automatiquement.

## 2. Lint statique (clang-tidy)

Le fichier `.clang-tidy` configure les vérifications activées
(clang-analyzer, bugprone, misc, portabilité) et en exclut certaines
trop bruyantes pour ce projet (magic numbers, paramètres facilement
inversables, include-cleaner, insecureAPI, internal-linkage).

### Lancer le lint

```bash
make lint
```

Les warnings affichés sont des suggestions d'amélioration. Ils ne font
pas échouer la cible (clang-tidy retourne 0 en l'absence d'erreur).

## 3. Analyse statique (cppcheck)

cppcheck analyse le code source et les tests pour détecter des
problèmes tels que des fuites de mémoire, des accès hors limites, des
fonctions inutilisées, etc.

### Lancer cppcheck

```bash
make cppcheck
```

Les informations de niveau `style` (fonctions qui pourraient être
statiques) sont affichées mais ne bloquent pas la procédure.

## 4. Sanitizers (ASan + UBSan)

Les sanitizers détectent à l'exécution :

- **AddressSanitizer (ASan)** : dépassements de tampon, utilisations
  après libération, fuites de mémoire.
- **UndefinedBehaviorSanitizer (UBSan)** : débordements d'entiers,
  divisions par zéro, pointeurs nulle, comportement indéfini.

### Lancer les tests sous sanitizers

```bash
make sanitize
```

Cette cible recompile l'exécutable de tests avec
`-fsanitize=address,undefined -fno-omit-frame-pointer` et l'exécute.
Si une erreur est détectée, le processus s'arrête avec un rapport
détaillé et un code de sortie non-nul.

## 5. Procédure complète

Pour lancer l'ensemble de la procédure qualité en une seule commande :

```bash
make quality
```

Cette cible exécute, dans l'ordre :

1. `format-check` : vérification du formatage,
2. `lint` : clang-tidy,
3. `cppcheck` : analyse statique,
4. `test` : 88 tests unitaires et d'intégration,
5. `sanitize` : tests sous AddressSanitizer et UndefinedBehaviorSanitizer.

Si une étape échoue, la procédure s'arrête et affiche l'erreur.

## Fichiers de configuration

| Fichier | Rôle |
| --- | --- |
| `.clang-format` | Règles de formatage clang-format. |
| `.clang-tidy` | Checks activés et exclus pour clang-tidy. |
| `Makefile` | Cibles qualité (format, lint, cppcheck, sanitize, quality). |

## Intégration continue

Il est recommandé d'exécuter `make quality` à chaque modification du
code source, avant tout commit, et idéalement dans une chaîne
d'intégration continue (CI) sur chaque push ou pull request.
