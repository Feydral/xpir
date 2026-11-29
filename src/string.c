#include <stdlib.h>
#include <string.h>

#include "xpir/string.h"

// ---------- String ----------

String xpir_string_new(void) {
    return (String) { NULL, 0, 0 };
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
