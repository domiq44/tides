/*
 * test.h
 * Rôle : framework de tests unitaires maison. Fournit les macros TEST,
 *        RUN_TEST, ASSERT, ASSERT_INT_EQ, ASSERT_LONG_EQ,
 *        ASSERT_DOUBLE_EQ et le récapitulatif final.
 */

#ifndef TEST_H
#define TEST_H

#include <stdio.h>

static int g_tests_run = 0;
static int g_tests_passed = 0;
static int g_tests_failed = 0;
static int g_current_test_failed = 0;

#define TEST(name) void name(void)

#define RUN_TEST(test)                                                                                                 \
    do {                                                                                                               \
        g_current_test_failed = 0;                                                                                     \
        printf("  RUN %s ... ", #test);                                                                                \
        fflush(stdout);                                                                                                \
        test();                                                                                                        \
        if (g_current_test_failed) {                                                                                   \
            printf("FAIL\n");                                                                                          \
            g_tests_failed++;                                                                                          \
        } else {                                                                                                       \
            printf("OK\n");                                                                                            \
            g_tests_passed++;                                                                                          \
        }                                                                                                              \
        g_tests_run++;                                                                                                 \
    } while (0)

#define ASSERT(cond)                                                                                                   \
    do {                                                                                                               \
        if (!(cond)) {                                                                                                 \
            g_current_test_failed = 1;                                                                                 \
            printf("FAILED at %s:%d: ASSERT %s\n", __FILE__, __LINE__, #cond);                                         \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)

#define ASSERT_INT_EQ(expected, actual)                                                                                \
    do {                                                                                                               \
        if ((int)(expected) != (int)(actual)) {                                                                        \
            g_current_test_failed = 1;                                                                                 \
            printf("FAILED at %s:%d: %s == %d, expected %d\n", __FILE__, __LINE__, #actual, (int)(actual),             \
                   (int)(expected));                                                                                   \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)

#define ASSERT_LONG_EQ(expected, actual)                                                                               \
    do {                                                                                                               \
        if ((long)(expected) != (long)(actual)) {                                                                      \
            g_current_test_failed = 1;                                                                                 \
            printf("FAILED at %s:%d: %s == %ld, expected %ld\n", __FILE__, __LINE__, #actual, (long)(actual),          \
                   (long)(expected));                                                                                  \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)

#define ASSERT_DOUBLE_EQ(expected, actual, tol)                                                                        \
    do {                                                                                                               \
        double _e = (double)(expected);                                                                                \
        double _a = (double)(actual);                                                                                  \
        if ((_e - _a) > (tol) || (_a - _e) > (tol)) {                                                                  \
            g_current_test_failed = 1;                                                                                 \
            printf("FAILED at %s:%d: %s == %f, expected %f (tol %f)\n", __FILE__, __LINE__, #actual, _a, _e, (tol));   \
            return;                                                                                                    \
        }                                                                                                              \
    } while (0)

static int test_summary(void) __attribute__((unused));
static int test_summary(void) {
    printf("\n%d tests run, %d passed, %d failed\n", g_tests_run, g_tests_passed, g_tests_failed);
    return g_tests_failed == 0 ? 0 : 1;
}

#endif
