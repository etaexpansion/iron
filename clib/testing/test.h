#ifndef IRON_CLIB_TESTING_TEST_H
#define IRON_CLIB_TESTING_TEST_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "clib/str/str.h"

/**
 * A minimal unit testing library.
 *
 * Write each test as a function, check behavior with the EXPECT and ASSERT
 * macros, and list the tests in TEST_MAIN:
 *
 *     #include "clib/testing/test.h"
 *
 *     static void addition(struct test *t) {
 *         EXPECT_EQ(t, 1 + 1, 2);
 *     }
 *
 *     TEST_MAIN(
 *         TEST_CASE(addition),
 *     )
 *
 * EXPECT macros record a failure and keep going. ASSERT macros record a
 * failure and return from the enclosing function, so they may only be used
 * directly inside a test function.
 */

/** The state of a single running test. */
struct test;

/** The signature of a test function. */
typedef void test_fn(struct test *t);

/** A named test function. */
struct test_case {
  struct str name;
  test_fn *fn;
};

/** Builds a test_case named after the given test function. */
#define TEST_CASE(fn) {STR_INIT(#fn), fn}

/**
 * Runs, in order, every case whose name contains filter, writing a report to
 * out. An empty filter runs every case. Returns the number of failed cases.
 */
int test_run(const struct test_case *cases, size_t count, struct str filter,
             FILE *out);

/**
 * Runs the cases and returns a process exit code. The filter is taken from
 * the first command line argument, falling back to the TESTBRIDGE_TEST_ONLY
 * environment variable set by `bazel test --test_filter`.
 */
int test_main(int argc, char **argv, const struct test_case *cases,
              size_t count, FILE *out);

/** Defines main for a test binary that runs the given TEST_CASE entries. */
#define TEST_MAIN(...)                                                         \
  int main(int argc, char **argv) {                                            \
    static const struct test_case cases[] = {__VA_ARGS__};                     \
    return test_main(argc, argv, cases, sizeof cases / sizeof cases[0],        \
                     stdout);                                                  \
  }

/**
 * Marks a function as taking a printf-style format string, so that compilers
 * which can check its arguments do so. format_index and first_argument_index
 * are the 1-based positions of the format string and of the first argument
 * it consumes. It expands to nothing on compilers without such a check.
 */
#if defined(__GNUC__) || defined(__clang__)
#define TEST_PRINTF_FORMAT(format_index, first_argument_index)                 \
  __attribute__((format(printf, format_index, first_argument_index)))
#else
#define TEST_PRINTF_FORMAT(format_index, first_argument_index)
#endif

/** Records a failure at the given location with a printf-style message. */
void test_fail(struct test *t, const char *file, int line, const char *format,
               ...) TEST_PRINTF_FORMAT(4, 5);

/** Checks a condition, recording a failure when it is false. */
bool test_check(struct test *t, const char *file, int line, bool condition,
                const char *expression);

/** Checks that two integers are equal. */
bool test_check_eq(struct test *t, const char *file, int line, intmax_t actual,
                   intmax_t expected, const char *actual_expression,
                   const char *expected_expression);

/**
 * Checks that two strings have the same length and bytes. On failure, both
 * are printed with their non-printable bytes escaped.
 */
bool test_check_str_eq(struct test *t, const char *file, int line,
                       struct str actual, struct str expected,
                       const char *actual_expression,
                       const char *expected_expression);

/** Expects that a condition is true. */
#define EXPECT(t, condition)                                                   \
  test_check((t), __FILE__, __LINE__, (condition), #condition)

/** Expects that two integer expressions are equal. */
#define EXPECT_EQ(t, actual, expected)                                         \
  test_check_eq((t), __FILE__, __LINE__, (intmax_t)(actual),                   \
                (intmax_t)(expected), #actual, #expected)

/** Expects that two struct str values are equal. */
#define EXPECT_STR_EQ(t, actual, expected)                                     \
  test_check_str_eq((t), __FILE__, __LINE__, (actual), (expected), #actual,    \
                    #expected)

/** Like EXPECT, but returns from the test on failure. */
#define ASSERT(t, condition)                                                   \
  do {                                                                         \
    if (!EXPECT(t, condition)) {                                               \
      return;                                                                  \
    }                                                                          \
  } while (0)

/** Like EXPECT_EQ, but returns from the test on failure. */
#define ASSERT_EQ(t, actual, expected)                                         \
  do {                                                                         \
    if (!EXPECT_EQ(t, actual, expected)) {                                     \
      return;                                                                  \
    }                                                                          \
  } while (0)

/** Like EXPECT_STR_EQ, but returns from the test on failure. */
#define ASSERT_STR_EQ(t, actual, expected)                                     \
  do {                                                                         \
    if (!EXPECT_STR_EQ(t, actual, expected)) {                                 \
      return;                                                                  \
    }                                                                          \
  } while (0)

#endif
