#pragma once

#include <stdbool.h>

/// Owning string. `buf` points to `capacity` allocated bytes, of which the
/// first `len` are used. NOT null-terminated, by design: always pass the
/// length along (e.g. printf("%.*s", (int)s.len, s.buf)).
/// `buf` is NULL when nothing is allocated (empty string).
typedef struct {
    char* buf;
    size_t len;
    size_t capacity;
} String;

/// Non-owning view of bytes. NOT null-terminated, never freed.
/// Valid only as long as the memory it points to is alive and unmoved.
typedef struct {
    const char* ptr;
    size_t len;
} Str;

// ---------- String ----------

/// Creates an empty string. Allocates nothing.
String xpir_string_new(void);

/// Creates an empty string with room for at least `capacity` bytes.
String xpir_string_with_capacity(size_t capacity);

/// Copies the slice's bytes into a new string.
/// The caller owns the result and must call xpir_string_free.
String xpir_string_from(Str slice);

/// Copies a C string (without its '\0') into a new string.
/// The caller owns the result and must call xpir_string_free.
/// cstr must not be NULL.
String xpir_string_from_cstr(const char* cstr);

/// Frees the string's memory and resets it to empty.
/// Calling it twice on the same string is harmless.
void xpir_string_free(String* string);

/// Sets the length to 0. Keeps the allocated memory.
void xpir_string_clear(String* string);

/// Appends the bytes of `tail`. May reallocate, which invalidates slices
/// pointing into the string. `tail` must NOT point into the same string.
void xpir_string_push(String* string, Str tail);

/// Appends a single byte. May reallocate (see xpir_string_push).
void xpir_string_push_char(String* string, char c);

/// Appends printf-style formatted text. May reallocate (see xpir_string_push).
void xpir_string_pushf(String* string, const char* fmt, ...);

/// Ensures the string can hold at least `capacity` bytes without
/// reallocating. May reallocate, which invalidates slices pointing into the string.
/// Does nothing if the capacity is already large enough.
void xpir_string_reserve(String* string, size_t capacity);

// ---------- Str ----------

/// Creates a slice viewing a C string (without its '\0'). Does not copy.
/// Valid only as long as cstr is alive. cstr must not be NULL.
Str xpir_str_from_cstr(const char* cstr);

/// Creates a slice viewing a string's bytes. Does not copy.
/// Becomes invalid when the string is freed or grows (realloc).
Str xpir_str_from_string(const String* string);

/// Returns the range [start, end) as a new slice. Does not copy.
/// Out-of-range values are clamped, so it never reads out of bounds.
Str xpir_str_slice(Str slice, size_t start, size_t end);

/// Returns true if both slices have the same length and the same bytes.
bool xpir_str_eq(Str a, Str b);

/// Returns true if the length is 0.
bool xpir_str_is_empty(Str slice);

/// Returns the byte at `i`. `i` must be < `len` (asserts).
char xpir_str_at(Str slice, size_t i);

/// Prints the slice to stdout.
void xpir_print(Str slice);

/// Prints the slice to stdout followed by a newline.
void xpir_println(Str slice);

/// Returns a null-terminated copy.
/// The caller must free() the result.
char* xpir_str_to_cstr(Str slice);