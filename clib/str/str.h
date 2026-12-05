#ifndef IRON_CLIB_STR_STR_H
#define IRON_CLIB_STR_STR_H

#include <stdbool.h>
#include <stddef.h>

/**
 * A string slice: a pointer to bytes and a count of them.
 *
 * A str is not null-terminated and may contain zero bytes. It does not own
 * its bytes, so it is only valid for as long as the memory it points into.
 * It is small and meant to be passed by value. The zero value is the empty
 * string.
 */
struct str {
  const char *data;
  size_t len;
};

/**
 * Initializes a str from a string literal, measuring it at compile time. It
 * expands to a brace-enclosed initializer rather than an expression, which
 * makes it the form to use for data with static storage duration: C99 does
 * not accept a compound literal such as STR there.
 *
 *     static const struct str keywords[] = {STR_INIT("fn"), STR_INIT("let")};
 */
#define STR_INIT(literal) {"" literal "", sizeof(literal) - 1}

/**
 * Builds a str from a string literal, measuring it at compile time. It is an
 * expression, so it can be passed, returned, and assigned. Use STR_INIT to
 * initialize static data.
 */
#define STR(literal) ((struct str)STR_INIT(literal))

/**
 * Builds a str from a null-terminated string, for values handed over by C
 * interfaces such as argv. A null pointer yields the empty string.
 */
struct str str_from_cstr(const char *cstr);

/** Returns whether two strings have the same length and bytes. */
bool str_eq(struct str a, struct str b);

/**
 * Returns the bytes of s from index start up to, but not including, index
 * end. Out of range indices are clamped to the string, so the result always
 * lies within s.
 */
struct str str_slice(struct str s, size_t start, size_t end);

/** Returns whether s begins with prefix. */
bool str_starts_with(struct str s, struct str prefix);

/** Returns whether s ends with suffix. */
bool str_ends_with(struct str s, struct str suffix);

/**
 * Finds the first occurrence of needle in s. On success, stores its index
 * and returns true. An empty needle is found at index 0.
 */
bool str_find(struct str s, struct str needle, size_t *index);

/** Returns whether needle occurs anywhere in s. */
bool str_contains(struct str s, struct str needle);

#endif
