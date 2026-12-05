#include "clib/str/str.h"

#include "testing/test.h"

static const struct str keywords[] = {STR("fn"), STR("let")};

static void literals_measure_themselves(struct test *t) {
    EXPECT_EQ(t, STR("").len, 0);
    EXPECT_EQ(t, STR("iron").len, 4);
    EXPECT_EQ(t, STR("a\0b").len, 3);
    EXPECT_EQ(t, keywords[1].len, 3);
    EXPECT_STR_EQ(t, keywords[0], STR("fn"));
}

static void from_cstr_measures_up_to_the_terminator(struct test *t) {
    EXPECT_STR_EQ(t, str_from_cstr("iron"), STR("iron"));
    EXPECT_STR_EQ(t, str_from_cstr(""), STR(""));
    EXPECT_EQ(t, str_from_cstr(NULL).len, 0);
}

static void eq_compares_length_and_bytes(struct test *t) {
    const char unterminated[] = {'f', 'n'};
    struct str fn = {unterminated, sizeof unterminated};
    EXPECT(t, str_eq(fn, STR("fn")));
    EXPECT(t, str_eq(STR("a\0b"), STR("a\0b")));
    EXPECT(t, !str_eq(STR("a\0b"), STR("a\0c")));
    EXPECT(t, !str_eq(STR("fn"), STR("fn main")));
    EXPECT(t, !str_eq(STR("fn"), STR("")));
}

static void eq_treats_the_zero_value_as_empty(struct test *t) {
    struct str zero = {0};
    EXPECT(t, str_eq(zero, zero));
    EXPECT(t, str_eq(zero, STR("")));
    EXPECT(t, !str_eq(zero, STR("x")));
}

static void slice_takes_a_half_open_range(struct test *t) {
    struct str s = STR("fn main");
    EXPECT_STR_EQ(t, str_slice(s, 0, 2), STR("fn"));
    EXPECT_STR_EQ(t, str_slice(s, 3, 7), STR("main"));
    EXPECT_STR_EQ(t, str_slice(s, 0, 7), s);
    EXPECT_STR_EQ(t, str_slice(s, 2, 2), STR(""));
    EXPECT(t, str_slice(s, 3, 7).data == s.data + 3);
}

static void slice_clamps_out_of_range_indices(struct test *t) {
    struct str s = STR("fn main");
    struct str zero = {0};
    EXPECT_STR_EQ(t, str_slice(s, 3, 100), STR("main"));
    EXPECT_STR_EQ(t, str_slice(s, 100, 200), STR(""));
    EXPECT_STR_EQ(t, str_slice(s, 5, 3), STR(""));
    EXPECT_STR_EQ(t, str_slice(zero, 0, 4), STR(""));
    EXPECT(t, str_slice(zero, 0, 4).data == NULL);
}

static void starts_with_matches_prefixes(struct test *t) {
    EXPECT(t, str_starts_with(STR("fn main"), STR("fn")));
    EXPECT(t, str_starts_with(STR("fn main"), STR("fn main")));
    EXPECT(t, str_starts_with(STR("fn main"), STR("")));
    EXPECT(t, !str_starts_with(STR("fn main"), STR("main")));
    EXPECT(t, !str_starts_with(STR("fn"), STR("fn main")));
}

static void ends_with_matches_suffixes(struct test *t) {
    EXPECT(t, str_ends_with(STR("fn main"), STR("main")));
    EXPECT(t, str_ends_with(STR("fn main"), STR("fn main")));
    EXPECT(t, str_ends_with(STR("fn main"), STR("")));
    EXPECT(t, !str_ends_with(STR("fn main"), STR("fn")));
    EXPECT(t, !str_ends_with(STR("main"), STR("fn main")));
}

static void find_reports_the_first_occurrence(struct test *t) {
    size_t index = 99;
    ASSERT(t, str_find(STR("abcabc"), STR("abc"), &index));
    EXPECT_EQ(t, index, 0);
    ASSERT(t, str_find(STR("abcabc"), STR("bc"), &index));
    EXPECT_EQ(t, index, 1);
    ASSERT(t, str_find(STR("abcabd"), STR("abd"), &index));
    EXPECT_EQ(t, index, 3);
    ASSERT(t, str_find(STR("a\0b"), STR("\0b"), &index));
    EXPECT_EQ(t, index, 1);
}

static void find_fails_without_touching_the_index(struct test *t) {
    size_t index = 99;
    EXPECT(t, !str_find(STR("abcabc"), STR("abd"), &index));
    EXPECT(t, !str_find(STR("ab"), STR("abc"), &index));
    EXPECT(t, !str_find(STR(""), STR("a"), &index));
    EXPECT_EQ(t, index, 99);
}

static void find_locates_the_empty_needle_at_the_start(struct test *t) {
    size_t index = 99;
    ASSERT(t, str_find(STR("abc"), STR(""), &index));
    EXPECT_EQ(t, index, 0);
    index = 99;
    ASSERT(t, str_find(STR(""), STR(""), &index));
    EXPECT_EQ(t, index, 0);
}

static void contains_reports_whether_a_needle_occurs(struct test *t) {
    EXPECT(t, str_contains(STR("fn main"), STR("n m")));
    EXPECT(t, str_contains(STR("fn main"), STR("")));
    EXPECT(t, !str_contains(STR("fn main"), STR("mian")));
}

TEST_MAIN(
    TEST_CASE(literals_measure_themselves),
    TEST_CASE(from_cstr_measures_up_to_the_terminator),
    TEST_CASE(eq_compares_length_and_bytes),
    TEST_CASE(eq_treats_the_zero_value_as_empty),
    TEST_CASE(slice_takes_a_half_open_range),
    TEST_CASE(slice_clamps_out_of_range_indices),
    TEST_CASE(starts_with_matches_prefixes),
    TEST_CASE(ends_with_matches_suffixes),
    TEST_CASE(find_reports_the_first_occurrence),
    TEST_CASE(find_fails_without_touching_the_index),
    TEST_CASE(find_locates_the_empty_needle_at_the_start),
    TEST_CASE(contains_reports_whether_a_needle_occurs),
)
