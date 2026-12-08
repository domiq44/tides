# Recommandations de codage - Projets C

Ce document recense l'ensemble des recommandations de codage applicables
aux projets écrits en C (code source de production et tests unitaires).
Il sert de référence pour toute modification ou ajout de code.

## 1. Cartouches de fichier

Chaque fichier de code (`.c` et `.h`, production comme tests) doit commencer
par un cartouche expliquant son rôle :

```c
/*
 * <nom_fichier>
 * Rôle : description courte de la responsabilité du fichier.
 */

#ifndef <GARDE_EN_TETE>
...
```

## 2. Structure des tests unitaires (AAA / Given-When-Then)

Chaque fonction de test `TEST(nom)` doit suivre le pattern **AAA** (Arrange /
Act / Assert), exprimé avec les commentaires `/* Given */`, `/* When */`,
`/* Then */` :

```c
TEST(test_nom) {
    /* Given : contexte et données d'entrée (préparation uniquement) */
    const char* entree = "...";
    Type valeur;

    /* When : exécution de l'action sous test */
    int rc = fonction_sous_test(entree, &valeur);

    /* Then : assertions uniquement, vérification du résultat attendu */
    ASSERT_INT_EQ(0, rc);
    ASSERT_INT_EQ(42, valeur.champ);
}
```

### Règles AAA strictes

| Bloc | Contenu autorisé |
|------|------------------|
| `/* Given */` | Déclaration des variables, initialisation des données d'entrée, appels de setup uniquement |
| `/* When */` | L'appel à la fonction/méthode sous test (une seule action) |
| `/* Then */` | Uniquement des assertions (`ASSERT_INT_EQ`, `ASSERT_DOUBLE_EQ`, etc.) |

**Interdit** : des appels `ASSERT_*` dans le bloc `Given` ou `When`. Les
assertions ne doivent apparaître que dans le bloc `Then`.

## 3. Principes architecturaux

### SRP (Single Responsibility Principle)

Chaque module a une responsabilité unique et bien définie.

Aucun module ne connaît les détails d'implémentation d'un autre au-delà
de son en-tête public.

### Thread-safety

Les variables statiques globales sont interdites dans les fonctions
publiques. Utiliser `_Thread_local` si un état par thread est nécessaire.

## 4. Qualité du code

### Compilation

- Standard C11 (`-std=c11`)
- Warnings activés (`-Wall -Wextra`)
- Pas de warnings à la compilation

### Pipeline qualité

Doit passer complètement :
- Vérification du formatage (clang-format)
- Analyse statique (clang-tidy, cppcheck)
- Tests unitaires et d'intégration
- Tests avec sanitizers (AddressSanitizer + UBSan, pas de fuite mémoire)

### Tests

- Chaque module de production a son fichier de test correspondant
- Toutes les fonctions `TEST()` suivent le pattern AAA
- Les fichiers de test commencent par un cartouche de rôle
- Pas de variables globales partagées entre tests

## 5. Données de référence

Les fichiers de données de référence doivent contenir des données réelles
issues d'une source officielle pour que tout rapport de précision soit
significatif.

## 6. Documentation

Toute modification de fonctionnalité doit être accompagnée de la mise à
jour des documents associés :
- Utilisation en ligne de commande
- Architecture et modules
- Référence des API publiques
- Modèle physique
- Évaluation de précision

Les documents doivent contenir un avertissement sur la précision du modèle
en tête lorsque celui-ci est une approximation.
