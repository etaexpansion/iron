#include "testing/test.h"

#include <stdlib.h>

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

static void passes(struct test *t) {
    EXPECT(t, true);
    EXPECT_EQ(t, 2 + 2, 4);
    EXPECT_STR_EQ(t, STR("iron"), STR("iron"));
}

static void fails_every_expectation(struct test *t) {
    EXPECT(t, 1 > 2);
    EXPECT_EQ(t, 2 + 2, 5);
    EXPECT_STR_EQ(t, STR("iron"), STR("rust"));
}

static void compares_unprintable_strings(struct test *t) {
    EXPECT_STR_EQ(t, STR("a\0b"), STR("a\0c"));
    EXPECT_STR_EQ(t, STR("\x7f"), STR("\xff"));
    EXPECT_STR_EQ(t, STR(""), STR("\n"));
}

static void stops_at_assertion(struct test *t) {
    ASSERT(t, false);
    test_fail(t, __FILE__, __LINE__, "unreachable");
}

static void stops_at_integer_assertion(struct test *t) {
    ASSERT_EQ(t, 1, 2);
    test_fail(t, __FILE__, __LINE__, "unreachable");
}

static void stops_at_string_assertion(struct test *t) {
    ASSERT_STR_EQ(t, STR("a"), STR("b"));
    test_fail(t, __FILE__, __LINE__, "unreachable");
}

static void continues_past_passing_assertions(struct test *t) {
    ASSERT(t, true);
    ASSERT_EQ(t, 1, 1);
    ASSERT_STR_EQ(t, STR("a"), STR("a"));
    test_fail(t, __FILE__, __LINE__, "reached");
}

static bool wrote(FILE *out, struct str expected) {
    static char buffer[4096];
    rewind(out);
    struct str written = {buffer, fread(buffer, 1, sizeof buffer, out)};
    return str_contains(written, expected);
}

static void passing_case_is_reported_ok(struct test *t) {
    const struct test_case cases[] = {TEST_CASE(passes)};
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_run(cases, COUNT(cases), STR(""), out), 0);
    EXPECT(t, wrote(out, STR("ok   passes\n")));
    EXPECT(t, wrote(out, STR("1 run, 0 failed\n")));
    fclose(out);
}

static void failing_case_reports_each_expectation(struct test *t) {
    const struct test_case cases[] = {TEST_CASE(fails_every_expectation)};
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_run(cases, COUNT(cases), STR(""), out), 1);
    EXPECT(t, wrote(out, STR("expected 1 > 2\n")));
    EXPECT(t, wrote(out, STR("expected 2 + 2 == 5, got 4 and 5\n")));
    EXPECT(t, wrote(out, STR("expected STR(\"iron\") == STR(\"rust\"), "
                             "got \"iron\" and \"rust\"\n")));
    EXPECT(t, wrote(out, STR("FAIL fails_every_expectation\n")));
    EXPECT(t, wrote(out, STR("1 run, 1 failed\n")));
    fclose(out);
}

static void unprintable_bytes_are_escaped_in_failures(struct test *t) {
    const struct test_case cases[] = {TEST_CASE(compares_unprintable_strings)};
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_run(cases, COUNT(cases), STR(""), out), 1);
    EXPECT(t, wrote(out, STR("got \"a\\x00b\" and \"a\\x00c\"\n")));
    EXPECT(t, wrote(out, STR("got \"\\x7f\" and \"\\xff\"\n")));
    EXPECT(t, wrote(out, STR("got \"\" and \"\\x0a\"\n")));
    fclose(out);
}

static void assertions_return_from_the_test(struct test *t) {
    const struct test_case cases[] = {
        TEST_CASE(stops_at_assertion),
        TEST_CASE(stops_at_integer_assertion),
        TEST_CASE(stops_at_string_assertion),
        TEST_CASE(continues_past_passing_assertions),
    };
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_run(cases, COUNT(cases), STR(""), out), 4);
    EXPECT(t, !wrote(out, STR("unreachable")));
    EXPECT(t, wrote(out, STR("reached")));
    fclose(out);
}

static void filter_selects_cases_by_substring(struct test *t) {
    const struct test_case cases[] = {
        TEST_CASE(passes),
        TEST_CASE(fails_every_expectation),
        TEST_CASE(stops_at_assertion),
    };
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_run(cases, COUNT(cases), STR("pass"), out), 0);
    EXPECT(t, wrote(out, STR("ok   passes\n")));
    EXPECT(t, !wrote(out, STR("fails_every_expectation")));
    EXPECT(t, wrote(out, STR("1 run, 0 failed\n")));
    fclose(out);
}

static void main_takes_the_filter_from_the_first_argument(struct test *t) {
    const struct test_case cases[] = {
        TEST_CASE(passes),
        TEST_CASE(fails_every_expectation),
    };
    char *passing[] = {"test", "passes"};
    char *failing[] = {"test", "fails"};
    FILE *out = tmpfile();
    ASSERT(t, out != NULL);

    EXPECT_EQ(t, test_main(2, passing, cases, COUNT(cases), out),
              EXIT_SUCCESS);
    EXPECT_EQ(t, test_main(2, failing, cases, COUNT(cases), out),
              EXIT_FAILURE);
    EXPECT(t, wrote(out, STR("1 run, 0 failed\n")));
    EXPECT(t, wrote(out, STR("1 run, 1 failed\n")));
    fclose(out);
}

TEST_MAIN(
    TEST_CASE(passing_case_is_reported_ok),
    TEST_CASE(failing_case_reports_each_expectation),
    TEST_CASE(unprintable_bytes_are_escaped_in_failures),
    TEST_CASE(assertions_return_from_the_test),
    TEST_CASE(filter_selects_cases_by_substring),
    TEST_CASE(main_takes_the_filter_from_the_first_argument),
)
