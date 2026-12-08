#pragma once

#include <stddef.h>

#include "xpir/allocator.h"

// ---------- Types ----------

/// Owning string, NOT null-terminated. nullptr as `allocator` means malloc.
/// The allocator must outlive the string.
typedef struct {
    char* buf;
    size_t len;
    size_t capacity;
    const Allocator* allocator;
} String;

/// Non-owning view of bytes, NOT null-terminated.
/// Valid only while the underlying memory is alive and unmoved.
typedef struct {
    const char* ptr;
    size_t len;
} Str;

/// Test on a single byte.
/// Used by chop_while, all and any.
typedef bool (*XpirCharPredicate)(char c);

// ---------- String ----------

/// Creates an empty string using malloc.
/// Allocates nothing yet.
String xpir_string_new(void);

/// Like xpir_string_new, but memory comes from `allocator`.
/// nullptr means malloc.
String xpir_string_new_in(const Allocator* allocator);

/// Creates an empty string with room for at least `capacity` bytes.
/// The caller must call xpir_string_free.
String xpir_string_with_capacity(size_t capacity);

/// Like xpir_string_with_capacity, but memory comes from `allocator`.
/// The caller must call xpir_string_free.
String xpir_string_with_capacity_in(size_t capacity, const Allocator* allocator);

/// Creates a string holding a copy of `slice`.
/// The caller must call xpir_string_free.
[[nodiscard]] String xpir_string_from(Str slice);

/// Like xpir_string_from, but memory comes from `allocator`.
/// The caller must call xpir_string_free.
[[nodiscard]] String xpir_string_from_in(Str slice, const Allocator* allocator);

/// Creates a string from a C string, without its '\0'. `cstr` must not be nullptr.
/// The caller must call xpir_string_free.
[[nodiscard]] String xpir_string_from_cstr(const char* cstr);

/// Like xpir_string_from_cstr, but memory comes from `allocator`.
/// The caller must call xpir_string_free.
[[nodiscard]] String xpir_string_from_cstr_in(const char* cstr, const Allocator* allocator);

/// Frees the memory and empties the string. Keeps the allocator.
/// Calling it twice is harmless.
void xpir_string_free(String* string);

/// Sets the length to 0.
/// Keeps the allocated memory.
void xpir_string_clear(String* string);

/// Appends `tail`, which must not point into the same string.
/// May reallocate, which invalidates slices into the string.
void xpir_string_push(String* string, Str tail);

/// Appends a single byte.
/// May reallocate, which invalidates slices into the string.
void xpir_string_push_char(String* string, char c);

/// Appends printf-style formatted text. Arguments must not point into the string.
/// May reallocate, which invalidates slices into the string.
void xpir_string_pushf(String* string, const char* fmt, ...);

/// Ensures room for at least `capacity` bytes in total.
/// May reallocate, which invalidates slices into the string.
void xpir_string_reserve(String* string, size_t capacity);

/// Copies the string, using the same allocator.
/// The caller must call xpir_string_free.
[[nodiscard]] String xpir_string_clone(const String* string);

/// Shortens the string to `new_len`, if it is longer.
/// Keeps the allocated memory.
void xpir_string_truncate(String* string, size_t new_len);

/// Removes the bytes in [start, end).
/// Out-of-range values are clamped.
void xpir_string_remove(String* string, size_t start, size_t end);

/// Inserts `text` at `idx` (clamped to `len`).
/// `text` must not point into the same string.
void xpir_string_insert(String* string, size_t idx, Str text);

/// Removes the last byte and writes it to `out` (may be nullptr).
/// Returns false if the string is empty.
bool xpir_string_pop(String* string, char* out);

/// Moves the contents out and leaves `string` empty, with the same allocator.
/// The caller must call xpir_string_free on the result.
[[nodiscard]] String xpir_string_take(String* string);

// ---------- Str ----------

/// Str expression from a string literal.
/// For static or global initializers use XPIR_STR_INIT.
#define XPIR_STR(lit) ((Str) XPIR_STR_INIT(lit))

/// Brace initializer for a Str from a string literal.
/// Only valid in initializers, including static and global ones.
#define XPIR_STR_INIT(lit) { .ptr = "" lit, .len = sizeof("" lit) - 1 }

/// Views a C string without its '\0', no copy.
/// `cstr` must not be nullptr and must outlive the slice.
Str xpir_str_from_cstr(const char* cstr);

/// Views the bytes of a string, no copy.
/// Invalid once the string is freed or reallocated.
Str xpir_str_from_string(const String* string);

/// Returns the range [start, end) without copying.
/// Out-of-range values are clamped.
Str xpir_str_slice(Str slice, size_t start, size_t end);

/// True if both slices have the same bytes.
/// The lengths must match too.
bool xpir_str_eq(Str a, Str b);

/// True if the length is 0.
/// `ptr` is not looked at.
bool xpir_str_is_empty(Str slice);

/// Returns the byte at `i`.
/// `i` must be < `len` (asserts).
char xpir_str_at(Str slice, size_t i);

/// Returns a null-terminated copy allocated with malloc.
/// The caller must free() it.
[[nodiscard]] char* xpir_str_to_cstr(Str slice);

/// Removes the first `n` bytes from `*slice` and returns them.
/// Takes everything if `n` is too large.
Str xpir_str_chop_left(Str* slice, size_t n);

/// Removes the last `n` bytes from `*slice` and returns them.
/// Takes everything if `n` is too large.
Str xpir_str_chop_right(Str* slice, size_t n);

/// Returns the part before `delimiter` and removes both from `*slice`.
/// If not found, returns everything and leaves `*slice` empty.
Str xpir_str_chop_by_char(Str* slice, char delimiter);

/// Removes the longest prefix matching `pred` and returns it.
/// The result may be empty.
Str xpir_str_chop_while(Str* slice, XpirCharPredicate pred);

/// Removes `prefix` from `*slice` and returns true.
/// Returns false and changes nothing if it does not start with it.
bool xpir_str_chop_prefix(Str* slice, Str prefix);

/// Returns the slice without leading ASCII whitespace.
/// Does not copy.
Str xpir_str_trim_left(Str slice);

/// Returns the slice without trailing ASCII whitespace.
/// Does not copy.
Str xpir_str_trim_right(Str slice);

/// Returns the slice without leading and trailing ASCII whitespace.
/// Does not copy.
Str xpir_str_trim(Str slice);

/// Returns the slice without leading and trailing `c` bytes.
/// Does not copy.
Str xpir_str_trim_char(Str slice, char c);

/// Returns the slice without `prefix`.
/// Unchanged if it does not start with it.
Str xpir_str_strip_prefix(Str slice, Str prefix);

/// Returns the slice without `suffix`.
/// Unchanged if it does not end with it.
Str xpir_str_strip_suffix(Str slice, Str suffix);

/// Returns the first `n` bytes.
/// Returns the whole slice if it is shorter.
Str xpir_str_take(Str slice, size_t n);

/// Returns the slice without its first `n` bytes.
/// Empty if `n` is too large.
Str xpir_str_skip(Str slice, size_t n);

/// Splits at the first `delimiter`, which is dropped.
/// Returns false and leaves the outputs untouched if not found.
bool xpir_str_split_once(Str slice, char delimiter, Str* before, Str* after);

/// True if `slice` begins with `prefix`.
/// An empty prefix always matches.
bool xpir_str_starts_with(Str slice, Str prefix);

/// True if `slice` ends with `suffix`.
/// An empty suffix always matches.
bool xpir_str_ends_with(Str slice, Str suffix);

/// True if `slice` equals `cstr`, ignoring its '\0'.
/// `cstr` must not be nullptr.
bool xpir_str_eq_cstr(Str slice, const char* cstr);

/// Finds the first `needle` and writes its index to `out_index` (may be nullptr).
/// Returns false if not found. An empty needle is found at 0.
bool xpir_str_find(Str slice, Str needle, size_t* out_index);

/// Finds the first `c` and writes its index to `out_index` (may be nullptr).
/// Returns false if not found.
bool xpir_str_find_char(Str slice, char c, size_t* out_index);

/// Finds the last `c` and writes its index to `out_index` (may be nullptr).
/// Returns false if not found.
bool xpir_str_rfind_char(Str slice, char c, size_t* out_index);

/// True if `needle` occurs in `slice`.
/// An empty needle always does.
bool xpir_str_contains(Str slice, Str needle);

/// Counts how often the byte `c` occurs.
/// Returns 0 for an empty slice.
size_t xpir_str_count_char(Str slice, char c);

/// True if every byte satisfies `pred`.
/// Also true for an empty slice.
bool xpir_str_all(Str slice, XpirCharPredicate pred);

/// True if at least one byte satisfies `pred`.
/// False for an empty slice.
bool xpir_str_any(Str slice, XpirCharPredicate pred);

/// Compares like memcmp and returns <0, 0 or >0.
/// A shorter prefix sorts first.
int xpir_str_cmp(Str a, Str b);

/// Parses a whole slice as a decimal integer with optional sign, no spaces.
/// Returns false on bad input or overflow, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_llong(Str slice, long long* out);

/// Like xpir_str_to_llong, but unsigned. No sign allowed.
/// Returns false on failure, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_ullong(Str slice, unsigned long long* out);

/// Like xpir_str_to_llong, but the value must fit into an int.
/// Returns false on failure, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_int(Str slice, int* out);

/// Like xpir_str_to_ullong, but the value must fit into an unsigned int.
/// Returns false on failure, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_uint(Str slice, unsigned int* out);

/// Like xpir_str_to_ullong, but the value must fit into a size_t.
/// Returns false on failure, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_size(Str slice, size_t* out);

/// Parses a whole slice of up to 63 bytes as a decimal number ("-2", "1e5").
/// Rejects spaces, hex, inf, nan and out-of-range values, `out` stays untouched.
[[nodiscard]] bool xpir_str_to_double(Str slice, double* out);

/// Like xpir_str_to_double, but the value must fit into a float.
/// Returns false on failure, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_float(Str slice, float* out);

/// Parses exactly "true" or "false".
/// Returns false otherwise, `out` is then untouched.
[[nodiscard]] bool xpir_str_to_bool(Str slice, bool* out);

#ifdef XPIR_STRIP_PREFIXES
// ---------- String ----------
#define string_new xpir_string_new
#define string_new_in xpir_string_new_in
#define string_with_capacity xpir_string_with_capacity
#define string_with_capacity_in xpir_string_with_capacity_in
#define string_from xpir_string_from
#define string_from_in xpir_string_from_in
#define string_from_cstr xpir_string_from_cstr
#define string_from_cstr_in xpir_string_from_cstr_in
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
#define STR(lit) XPIR_STR(lit)
#define STR_INIT(lit) XPIR_STR_INIT(lit)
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
#define str_eq_cstr xpir_str_eq_cstr
#define str_find xpir_str_find
#define str_find_char xpir_str_find_char
#define str_rfind_char xpir_str_rfind_char
#define str_contains xpir_str_contains
#define str_count_char xpir_str_count_char
#define str_all xpir_str_all
#define str_any xpir_str_any
#define str_cmp xpir_str_cmp
#define str_to_llong xpir_str_to_llong
#define str_to_ullong xpir_str_to_ullong
#define str_to_int xpir_str_to_int
#define str_to_uint xpir_str_to_uint
#define str_to_size xpir_str_to_size
#define str_to_float xpir_str_to_float
#define str_to_double xpir_str_to_double
#define str_to_bool xpir_str_to_bool
#endif
