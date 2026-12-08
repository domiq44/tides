/*
 * test_utils.c
 * Rôle : tests unitaires du module utils (tri de paires d'entiers partagees).
 */

#include "support/test.h"
#include "utils.h"

/* Vérifie que sort_int_pairs trie deux tableaux paralleles par cle croissante. */
TEST(test_utils_sort_int_pairs_sorts_by_key) {
    /* Given */
    int keys[] = {3, 1, 2};
    int values[] = {30, 10, 20};
    int n = 3;

    /* When */
    sort_int_pairs(keys, values, n);

    /* Then */
    ASSERT_INT_EQ(1, keys[0]);
    ASSERT_INT_EQ(2, keys[1]);
    ASSERT_INT_EQ(3, keys[2]);
    ASSERT_INT_EQ(10, values[0]);
    ASSERT_INT_EQ(20, values[1]);
    ASSERT_INT_EQ(30, values[2]);
}

/* Vérifie que sort_int_pairs ne modifie pas un tableau deja trie. */
TEST(test_utils_sort_int_pairs_already_sorted) {
    /* Given */
    int keys[] = {1, 2, 3};
    int values[] = {10, 20, 30};
    int n = 3;

    /* When */
    sort_int_pairs(keys, values, n);

    /* Then */
    ASSERT_INT_EQ(1, keys[0]);
    ASSERT_INT_EQ(2, keys[1]);
    ASSERT_INT_EQ(3, keys[2]);
    ASSERT_INT_EQ(10, values[0]);
    ASSERT_INT_EQ(20, values[1]);
    ASSERT_INT_EQ(30, values[2]);
}

/* Vérifie que sort_int_pairs traite un tableau d'un seul element sans plantage. */
TEST(test_utils_sort_int_pairs_single_element) {
    /* Given */
    int keys[] = {5};
    int values[] = {50};
    int n = 1;

    /* When */
    sort_int_pairs(keys, values, n);

    /* Then */
    ASSERT_INT_EQ(5, keys[0]);
    ASSERT_INT_EQ(50, values[0]);
}
