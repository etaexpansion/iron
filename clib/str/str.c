#include "clib/str/str.h"

#include <string.h>

struct str str_from_cstr(const char *cstr) {
    if (cstr == NULL) {
        return (struct str){0};
    }
    return (struct str){cstr, strlen(cstr)};
}

bool str_eq(struct str a, struct str b) {
    if (a.len != b.len) {
        return false;
    }
    if (a.len == 0) {
        return true;
    }
    return memcmp(a.data, b.data, a.len) == 0;
}

struct str str_slice(struct str s, size_t start, size_t end) {
    if (s.len == 0) {
        return s;
    }
    if (end > s.len) {
        end = s.len;
    }
    if (start > end) {
        start = end;
    }
    return (struct str){s.data + start, end - start};
}

bool str_starts_with(struct str s, struct str prefix) {
    if (prefix.len > s.len) {
        return false;
    }
    return str_eq(str_slice(s, 0, prefix.len), prefix);
}

bool str_ends_with(struct str s, struct str suffix) {
    if (suffix.len > s.len) {
        return false;
    }
    return str_eq(str_slice(s, s.len - suffix.len, s.len), suffix);
}

bool str_find(struct str s, struct str needle, size_t *index) {
    if (needle.len > s.len) {
        return false;
    }
    for (size_t i = 0; i <= s.len - needle.len; i++) {
        if (str_eq(str_slice(s, i, i + needle.len), needle)) {
            *index = i;
            return true;
        }
    }
    return false;
}

bool str_contains(struct str s, struct str needle) {
    size_t index;
    return str_find(s, needle, &index);
}
