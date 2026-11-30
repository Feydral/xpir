#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <stdarg.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>

#include "xpir/string.h"


// ---------- String ----------

String xpir_string_new(void) {
    return (String) { NULL, 0, 0 };
}

String xpir_string_with_capacity(size_t capacity) {
    String string = xpir_string_new();
    xpir_string_reserve(&string, capacity);
    return string;
}

String xpir_string_from(Str slice) {
    size_t len = slice.len;
    char* buf = malloc(len);

    if (buf == NULL) {
        abort();
    }
    
    memcpy(buf, slice.ptr, len);
    return (String) { buf, len, len };
}

String xpir_string_from_cstr(const char* cstr) {
    size_t len = strlen(cstr);
    char* buf = malloc(len);

    if (buf == NULL) {
        abort();
    }
    
    memcpy(buf, cstr, len);
    return (String) { buf, len, len };
}

void xpir_string_free(String* string) {
    free(string->buf);
    string->buf = NULL;
    string->len = 0;
    string->capacity = 0;
}

void xpir_string_clear(String* string) {
    string->len = 0;
}

void xpir_string_push(String* string, Str tail) {
    if (tail.len == 0) {
        return;
    }

    xpir_string_reserve(string, string->len + tail.len);
    memcpy(string->buf + string->len, tail.ptr, tail.len);
    string->len += tail.len;
}

void xpir_string_push_char(String* string, char c) {
    xpir_string_push(string, (Str) { &c, 1 });
}

void xpir_string_pushf(String* string, const char* fmt, ...) {
    va_list args;
    va_list args_copy;
    va_start(args, fmt);
    va_copy(args_copy, args);

    int count = vsnprintf(NULL, 0, fmt, args);
    va_end(args);

    if (count < 0) {
        va_end(args_copy);
        abort();
    }

    size_t n = (size_t) count;
    xpir_string_reserve(string, string->len + n + 1);
    vsnprintf(string->buf + string->len, n + 1, fmt, args_copy);
    string->len += n;
    va_end(args_copy);
}

void xpir_string_reserve(String* string, size_t capacity) {
    if (capacity <= string->capacity) {
        return;
    }

    size_t new_capacity = string->capacity == 0 ? 16 : string->capacity;
    while (new_capacity < capacity) {
        new_capacity *= 2;
    }

    char* buf = realloc(string->buf, new_capacity);
    if (buf == NULL) {
        abort();
    }

    string->buf = buf;
    string->capacity = new_capacity;
}

String xpir_string_clone(const String* string) {
    String clone = xpir_string_with_capacity(string->len);

    if (string->len > 0) {
        memcpy(clone.buf, string->buf, string->len);
    }

    clone.len = string->len;
    return clone;
}

void xpir_string_truncate(String* string, size_t new_len) {
    if (new_len >= string->len) {
        return;
    }

    string->len = new_len;
}

void xpir_string_remove(String* string, size_t start, size_t end) {
    if (start >= string->len || start >= end) {
        return;
    }

    if (end > string->len) {
        end = string->len;
    }

    size_t removed = end - start;
    size_t remaining = string->len - end;

    memmove(string->buf + start, string->buf + end, remaining);
    string->len -= removed;
}

void xpir_string_insert(String* string, size_t idx, Str text) {
    if (text.len == 0) {
        return;
    }

    if (idx > string->len) {
        idx = string->len;
    }

    xpir_string_reserve(string, string->len + text.len);

    memmove(string->buf + idx + text.len, string->buf + idx, string->len - idx);
    memcpy(string->buf + idx, text.ptr, text.len);

    string->len += text.len;
}

bool xpir_string_pop(String* string, char* out) {
    if (string->len == 0) {
        return false;
    }

    string->len--;
    if (out != NULL) {
        *out = string->buf[string->len];
    }
    return true;
}

String xpir_string_take(String* string) {
    String taken = *string;
    *string = xpir_string_new();
    return taken;
}

// ---------- Str ----------

Str xpir_str_from_cstr(const char* cstr) {
    return (Str) { cstr, strlen(cstr) };
}

Str xpir_str_from_string(const String* string) {
    return (Str) { string->buf, string->len };
}

Str xpir_str_slice(const Str slice, size_t start, size_t end) {
    if (end > slice.len) {
        end = slice.len;
    }

    if (start > end) {
        start = end;
    }

    return (Str) { slice.ptr + start, end - start };
}

bool xpir_str_eq(Str a, Str b) {
    if (a.len != b.len) {
        return false;
    }

    for (size_t i = 0; i < a.len; i++) {
        if (a.ptr[i] != b.ptr[i]) {
            return false;
        }
    }

    return true;
}

bool xpir_str_is_empty(Str slice) {
    return slice.len == 0 ? true : false;
}

char xpir_str_at(Str slice, size_t i) {
    assert(i < slice.len);
    return slice.ptr[i];
}

char* xpir_str_to_cstr(Str slice) {
    char* buf = malloc(slice.len + 1);
    if (buf == NULL) {
        abort();
    }

    if (slice.len > 0) {
        memcpy(buf, slice.ptr, slice.len);
    }

    buf[slice.len] = '\0';
    return buf;
}

Str xpir_str_chop_left(Str* slice, size_t n) {
    Str head = xpir_str_slice(*slice, 0, n);
    *slice = xpir_str_slice(*slice, n, slice->len);
    return head;
}

Str xpir_str_chop_right(Str* slice, size_t n) {
    size_t cut = n > slice->len ? slice->len : n;
    Str tail = xpir_str_slice(*slice, slice->len - cut, slice->len);
    *slice = xpir_str_slice(*slice, 0, slice->len - cut);
    return tail;
}

Str xpir_str_chop_by_char(Str* slice, char delimiter) {
    size_t index;
    if (!xpir_str_find_char(*slice, delimiter, &index)) {
        return xpir_str_chop_left(slice, slice->len);
    }

    Str head = xpir_str_slice(*slice, 0, index);
    *slice = xpir_str_slice(*slice, index + 1, slice->len);
    return head;
}

Str xpir_str_chop_while(Str* slice, XpirCharPredicate pred) {
    size_t i = 0;
    while (i < slice->len && pred(slice->ptr[i])) {
        i++;
    }
    return xpir_str_chop_left(slice, i);
}

bool xpir_str_chop_prefix(Str* slice, Str prefix) {
    if (!xpir_str_starts_with(*slice, prefix)) {
        return false;
    }

    xpir_str_chop_left(slice, prefix.len);
    return true;
}

Str xpir_str_trim_left(Str slice) {
    size_t start = 0;
    while (start < slice.len && isspace((unsigned char) slice.ptr[start])) {
        start++;
    }
    return xpir_str_slice(slice, start, slice.len);
}

Str xpir_str_trim_right(Str slice) {
    size_t end = slice.len;
    while (end > 0 && isspace((unsigned char) slice.ptr[end - 1])) {
        end--;
    }
    return xpir_str_slice(slice, 0, end);
}

Str xpir_str_trim(Str slice) {
    return xpir_str_trim_right(xpir_str_trim_left(slice));
}

Str xpir_str_trim_char(Str slice, char c) {
    size_t start = 0;
    size_t end = slice.len;

    while (start < end && slice.ptr[start] == c) {
        start++;
    }
    while (end > start && slice.ptr[end - 1] == c) {
        end--;
    }

    return xpir_str_slice(slice, start, end);
}

Str xpir_str_strip_prefix(Str slice, Str prefix) {
    if (prefix.len > slice.len) {
        return slice;
    }

    if (xpir_str_eq(xpir_str_slice(slice, 0, prefix.len), prefix)) {
        return xpir_str_slice(slice, prefix.len, slice.len);
    }

    return slice;
}

Str xpir_str_strip_suffix(Str slice, Str suffix) {
    if (suffix.len > slice.len) {
        return slice;
    }

    size_t start = slice.len - suffix.len;
    if (xpir_str_eq(xpir_str_slice(slice, start, slice.len), suffix)) {
        return xpir_str_slice(slice, 0, start);
    }

    return slice;
}

Str xpir_str_take(Str slice, size_t n) {
    return xpir_str_slice(slice, 0, n);
}

Str xpir_str_skip(Str slice, size_t n) {
    return xpir_str_slice(slice, n, slice.len);
}

bool xpir_str_split_once(Str slice, char delimiter, Str* before, Str* after) {
    size_t index;
    if (!xpir_str_find_char(slice, delimiter, &index)) {
        return false;
    }

    *before = xpir_str_slice(slice, 0, index);
    *after = xpir_str_slice(slice, index + 1, slice.len);
    return true;
}

bool xpir_str_starts_with(Str slice, Str prefix) {
    if (prefix.len > slice.len) {
        return false;
    }

    return xpir_str_eq(xpir_str_slice(slice, 0, prefix.len), prefix);
}

bool xpir_str_ends_with(Str slice, Str suffix) {
    if (suffix.len > slice.len) {
        return false;
    }

    return xpir_str_eq(xpir_str_slice(slice, slice.len - suffix.len, slice.len), suffix);
}

bool xpir_str_eq_cstr(Str slice, const char* cstr) {
    return xpir_str_eq(slice, xpir_str_from_cstr(cstr));
}

bool xpir_str_find(Str slice, Str needle, size_t* out_index) {
    if (needle.len > slice.len) {
        return false;
    }

    for (size_t i = 0; i + needle.len <= slice.len; i++) {
        if (xpir_str_eq(xpir_str_slice(slice, i, i + needle.len), needle)) {
            if (out_index != NULL) {
                *out_index = i;
            }
            return true;
        }
    }

    return false;
}

bool xpir_str_find_char(Str slice, char c, size_t* out_index) {
    for (size_t i = 0; i < slice.len; i++) {
        if (slice.ptr[i] == c) {
            if (out_index != NULL) {
                *out_index = i;
            }
            return true;
        }
    }

    return false;
}

bool xpir_str_rfind_char(Str slice, char c, size_t* out_index) {
    for (size_t i = slice.len; i > 0; i--) {
        if (slice.ptr[i - 1] == c) {
            if (out_index != NULL) {
                *out_index = i - 1;
            }
            return true;
        }
    }

    return false;
}

bool xpir_str_contains(Str slice, Str needle) {
    return xpir_str_find(slice, needle, NULL);
}

size_t xpir_str_count_char(Str slice, char c) {
    size_t count = 0;
    for (size_t i = 0; i < slice.len; i++) {
        if (slice.ptr[i] == c) {
            count++;
        }
    }
    return count;
}

bool xpir_str_all(Str slice, XpirCharPredicate pred) {
    for (size_t i = 0; i < slice.len; i++) {
        if (!pred(slice.ptr[i])) {
            return false;
        }
    }
    return true;
}

bool xpir_str_any(Str slice, XpirCharPredicate pred) {
    for (size_t i = 0; i < slice.len; i++) {
        if (pred(slice.ptr[i])) {
            return true;
        }
    }
    return false;
}

int xpir_str_cmp(Str a, Str b) {
    size_t min = a.len < b.len ? a.len : b.len;

    for (size_t i = 0; i < min; i++) {
        unsigned char x = (unsigned char) a.ptr[i];
        unsigned char y = (unsigned char) b.ptr[i];
        if (x != y) {
            return x < y ? -1 : 1;
        }
    }

    if (a.len == b.len) return 0;
    return a.len < b.len ? -1 : 1;
}

static bool parse_magnitude(Str slice, size_t start, unsigned long long limit, unsigned long long* out) {
    if (start >= slice.len) {
        return false;
    }

    unsigned long long value = 0;
    for (size_t i = start; i < slice.len; i++) {
        char c = slice.ptr[i];
        if (c < '0' || c > '9') {
            return false;
        }

        unsigned long long digit = (unsigned long long) (c - '0');
        if (value > (limit - digit) / 10) {
            return false;
        }

        value = value * 10 + digit;
    }

    *out = value;
    return true;
}

bool xpir_str_to_llong(Str slice, long long* out) {
    bool negative = false;
    size_t start = 0;

    if (slice.len > 0 && (slice.ptr[0] == '-' || slice.ptr[0] == '+')) {
        negative = slice.ptr[0] == '-';
        start = 1;
    }

    unsigned long long min_magnitude = (unsigned long long) LLONG_MAX + 1;
    unsigned long long limit = negative ? min_magnitude : (unsigned long long) LLONG_MAX;
    unsigned long long magnitude;

    if (!parse_magnitude(slice, start, limit, &magnitude)) {
        return false;
    }

    if (negative) {
        *out = (magnitude == min_magnitude) ? LLONG_MIN : -(long long) magnitude;
    } else {
        *out = (long long) magnitude;
    }

    return true;
}

bool xpir_str_to_ullong(Str slice, unsigned long long* out) {
    return parse_magnitude(slice, 0, ULLONG_MAX, out);
}

bool xpir_str_to_int(Str slice, int* out) {
    long long value;
    if (!xpir_str_to_llong(slice, &value)) {
        return false;
    }
    if (value < INT_MIN || value > INT_MAX) {
        return false;
    }

    *out = (int) value;
    return true;
}

bool xpir_str_to_uint(Str slice, unsigned int* out) {
    unsigned long long value;
    if (!xpir_str_to_ullong(slice, &value)) {
        return false;
    }
    if (value > UINT_MAX) {
        return false;
    }

    *out = (unsigned int) value;
    return true;
}

bool xpir_str_to_size(Str slice, size_t* out) {
    unsigned long long value;
    if (!xpir_str_to_ullong(slice, &value)) {
        return false;
    }
    if (value > SIZE_MAX) {
        return false;
    }

    *out = (size_t) value;
    return true;
}

bool xpir_str_to_double(Str slice, double* out) {
    char buf[64];
    if (slice.len == 0 || slice.len >= sizeof buf) {
        return false;
    }

    for (size_t i = 0; i < slice.len; i++) {
        char c = slice.ptr[i];
        bool allowed = (c >= '0' && c <= '9') || c == '+' || c == '-' ||
                       c == '.' || c == 'e' || c == 'E';
        if (!allowed) {
            return false;
        }
    }

    memcpy(buf, slice.ptr, slice.len);
    buf[slice.len] = '\0';

    errno = 0;
    char* end;
    double value = strtod(buf, &end);

    if (end != buf + slice.len) {
        return false;
    }
    if (errno == ERANGE) {
        return false;
    }

    *out = value;
    return true;
}

bool xpir_str_to_float(Str slice, float* out) {
    double value;
    if (!xpir_str_to_double(slice, &value)) {
        return false;
    }
    if (value > FLT_MAX || value < -FLT_MAX) {
        return false;
    }

    *out = (float) value;
    return true;
}

bool xpir_str_to_bool(Str slice, bool* out) {
    if (xpir_str_eq_cstr(slice, "true")) {
        *out = true;
        return true;
    }
    if (xpir_str_eq_cstr(slice, "false")) {
        *out = false;
        return true;
    }
    return false;
}
