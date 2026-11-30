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

/// Predicate on a single byte, used by the *_while functions.
typedef bool (*XpirCharPredicate)(char c);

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

/// Creates an independent copy of a string.
/// The caller owns the result and must call xpir_string_free.
String xpir_string_clone(const String* string);

/// Shortens the string to `new_len`. Does nothing if it is already shorter.
/// Keeps the allocated memory.
void xpir_string_truncate(String* string, size_t new_len);

/// Removes the range [start, end). Out-of-range values are clamped.
void xpir_string_remove(String* string, size_t start, size_t end);

/// Inserts `text` at index `idx` (clamped to `len`).
/// `text` must NOT point into the same string.
void xpir_string_insert(String* string, size_t idx, Str text);

/// Removes the last byte and writes it to `out` (may be NULL).
/// Returns false if the string is empty.
bool xpir_string_pop(String* string, char* out);

/// Moves the contents out and leaves `string` empty.
/// The caller owns the result and must call xpir_string_free.
String xpir_string_take(String* string);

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

/// Returns a null-terminated copy.
/// The caller must free() the result.
char* xpir_str_to_cstr(Str slice);

/// Removes the first `n` bytes from `*slice` and returns them.
/// If `n` is larger than the length, everything is removed.
Str xpir_str_chop_left(Str* slice, size_t n);

/// Removes the last `n` bytes from `*slice` and returns them.
/// If `n` is larger than the length, everything is removed.
Str xpir_str_chop_right(Str* slice, size_t n);

/// Returns everything before the first `delimiter` and removes it, together
/// with the delimiter, from `*slice`. If not found, returns all of `*slice`
/// and leaves it empty.
Str xpir_str_chop_by_char(Str* slice, char delimiter);

/// Removes the longest prefix whose bytes all satisfy `pred` and returns it.
/// The result may be empty.
Str xpir_str_chop_while(Str* slice, XpirCharPredicate pred);

/// If `*slice` starts with `prefix`, removes it and returns true.
/// Otherwise returns false and leaves `*slice` unchanged.
bool xpir_str_chop_prefix(Str* slice, Str prefix);

/// Removes leading ASCII whitespace.
Str xpir_str_trim_left(Str slice);

/// Removes trailing ASCII whitespace.
Str xpir_str_trim_right(Str slice);

/// Removes leading and trailing ASCII whitespace.
Str xpir_str_trim(Str slice);

/// Removes leading and trailing occurrences of the byte `c`.
Str xpir_str_trim_char(Str slice, char c);

/// Removes `prefix` if present, otherwise returns `slice` unchanged.
Str xpir_str_strip_prefix(Str slice, Str prefix);

/// Removes `suffix` if present, otherwise returns `slice` unchanged.
Str xpir_str_strip_suffix(Str slice, Str suffix);

/// Returns the first `n` bytes (or all, if shorter).
Str xpir_str_take(Str slice, size_t n);

/// Returns the slice without its first `n` bytes.
Str xpir_str_skip(Str slice, size_t n);

/// Splits at the first `delimiter` (dropped). On success returns true and
/// sets `before` and `after`. Returns false if not found; outputs are then
/// untouched.
bool xpir_str_split_once(Str slice, char delimiter, Str* before, Str* after);

/// Returns true if `slice` begins with `prefix`.
bool xpir_str_starts_with(Str slice, Str prefix);

/// Returns true if `slice` ends with `suffix`.
bool xpir_str_ends_with(Str slice, Str suffix);

#ifndef XPIR_FULL_NAMES
// ---------- String ----------
#define string_new xpir_string_new
#define string_with_capacity xpir_string_with_capacity
#define string_from xpir_string_from
#define string_from_cstr xpir_string_from_cstr
#define string_free xpir_string_free
#define string_clear xpir_string_clear
#define string_push xpir_string_push
#define string_push_char xpir_string_push_char
#define string_pushf xpir_string_pushf
#define string_reserve xpir_string_reserve
#define string_clone xpir_string_clone
#define string_truncate xpir_string_truncate
#define string_remove xpir_string_remove
#define string_insert xpir_string_insert
#define string_pop xpir_string_pop
#define string_take xpir_string_take

// ---------- Str ----------
#define str_eq xpir_str_eq
#define str_is_empty xpir_str_is_empty
#define str_at xpir_str_at
#define str_slice xpir_str_slice
#define str_from_cstr xpir_str_from_cstr
#define str_from_string xpir_str_from_string
#define str_to_cstr xpir_str_to_cstr
#define str_chop_left xpir_str_chop_left
#define str_chop_right xpir_str_chop_right
#define str_chop_by_char xpir_str_chop_by_char
#define str_chop_while xpir_str_chop_while
#define str_chop_prefix xpir_str_chop_prefix
#define str_trim_left xpir_str_trim_left
#define str_trim_right xpir_str_trim_right
#define str_trim xpir_str_trim
#define str_trim_char xpir_str_trim_char
#define str_strip_prefix xpir_str_strip_prefix
#define str_strip_suffix xpir_str_strip_suffix
#define str_take xpir_str_take
#define str_skip xpir_str_skip
#define str_split_once xpir_str_split_once
#define str_starts_with xpir_str_starts_with
#define str_ends_with xpir_str_ends_with
#endif