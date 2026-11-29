#pragma once

#include <stdbool.h>

typedef struct {
    char* buf;
    size_t len;
    size_t capacity;
} String;

typedef struct {
    const char* ptr;
    size_t len;
} Str;

String xpir_string_new(void);
String xpir_string_from(Str slice);
String xpir_string_from_cstr(const char* cstr);
void xpir_string_free(String* string);
void xpir_string_clear(String* string);
void xpir_string_push(String* string, Str tail);
void xpir_string_push_char(String* string, char c);
void xpir_string_pushf(String* string, const char* fmt, ...);

Str xpir_str_from_cstr(const char* cstr);
Str xpir_str_from_string(const String* string);
Str xpir_str_slice(Str slice, size_t start, size_t end);
bool xpir_str_eq(Str a, Str b);