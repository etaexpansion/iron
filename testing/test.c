#include "testing/test.h"

#include <inttypes.h>
#include <stdarg.h>
#include <stdlib.h>

struct test {
    FILE *out;
    int failures;
};

int test_run(const struct test_case *cases, size_t count, struct str filter,
             FILE *out) {
    int ran = 0;
    int failed = 0;
    for (size_t i = 0; i < count; i++) {
        const struct test_case *c = &cases[i];
        if (!str_contains(c->name, filter)) {
            continue;
        }
        struct test t = {out, 0};
        c->fn(&t);
        ran++;
        if (t.failures > 0) {
            failed++;
            fputs("FAIL ", out);
        } else {
            fputs("ok   ", out);
        }
        fwrite(c->name.data, 1, c->name.len, out);
        fputc('\n', out);
    }
    fprintf(out, "%d run, %d failed\n", ran, failed);
    return failed;
}

int test_main(int argc, char **argv, const struct test_case *cases,
              size_t count, FILE *out) {
    const char *filter = argc > 1 ? argv[1] : getenv("TESTBRIDGE_TEST_ONLY");
    if (test_run(cases, count, str_from_cstr(filter), out) > 0) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

void test_fail(struct test *t, const char *file, int line, const char *format,
               ...) {
    t->failures++;
    fprintf(t->out, "%s:%d: ", file, line);
    va_list args;
    va_start(args, format);
    vfprintf(t->out, format, args);
    va_end(args);
    fputc('\n', t->out);
}

bool test_check(struct test *t, const char *file, int line, bool condition,
                const char *expression) {
    if (!condition) {
        test_fail(t, file, line, "expected %s", expression);
    }
    return condition;
}

bool test_check_eq(struct test *t, const char *file, int line, intmax_t actual,
                   intmax_t expected, const char *actual_expression,
                   const char *expected_expression) {
    bool equal = actual == expected;
    if (!equal) {
        test_fail(t, file, line,
                  "expected %s == %s, got %" PRIdMAX " and %" PRIdMAX,
                  actual_expression, expected_expression, actual, expected);
    }
    return equal;
}

static void print_escaped(FILE *out, struct str s) {
    fputc('"', out);
    for (size_t i = 0; i < s.len; i++) {
        unsigned char byte = (unsigned char)s.data[i];
        if (byte >= 0x20 && byte < 0x7f) {
            fputc(byte, out);
        } else {
            fprintf(out, "\\x%02x", byte);
        }
    }
    fputc('"', out);
}

bool test_check_str_eq(struct test *t, const char *file, int line,
                       struct str actual, struct str expected,
                       const char *actual_expression,
                       const char *expected_expression) {
    bool equal = str_eq(actual, expected);
    if (!equal) {
        t->failures++;
        fprintf(t->out, "%s:%d: expected %s == %s, got ", file, line,
                actual_expression, expected_expression);
        print_escaped(t->out, actual);
        fputs(" and ", t->out);
        print_escaped(t->out, expected);
        fputc('\n', t->out);
    }
    return equal;
}
