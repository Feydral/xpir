#pragma once

#include <stdint.h>

#include "xpir/string.h"

// ---------- PrintArg ----------

/// Type of a print argument.
/// Selects the member of PrintArg.as that is set.
typedef enum {
    PRINT_BOOL,
    PRINT_CHAR,
    PRINT_I64,
    PRINT_U64,
    PRINT_F64,
    PRINT_CSTR,
    PRINT_STR,
    PRINT_PTR,
} PrintKind;

/// One type-tagged print argument.
/// Built by XPIR_ARG, you rarely need it directly.
typedef struct {
    PrintKind kind;
    union {
        bool b;
        char c;
        int64_t i;
        uint64_t u;
        double f;
        const char* cstr;
        Str str;
        const void* ptr;
    } as;
} PrintArg;

/// Constructors wrapping a value in a PrintArg, one per kind.
/// XPIR_ARG picks the right one.
static inline PrintArg xpir_arg_bool(bool v) { return (PrintArg) { .kind = PRINT_BOOL, .as.b = v }; }
static inline PrintArg xpir_arg_char(char v) { return (PrintArg) { .kind = PRINT_CHAR, .as.c = v }; }
static inline PrintArg xpir_arg_i64(int64_t v) { return (PrintArg) { .kind = PRINT_I64, .as.i = v }; }
static inline PrintArg xpir_arg_u64(uint64_t v) { return (PrintArg) { .kind = PRINT_U64, .as.u = v }; }
static inline PrintArg xpir_arg_f64(double v) { return (PrintArg) { .kind = PRINT_F64, .as.f = v }; }
static inline PrintArg xpir_arg_cstr(const char* v) { return (PrintArg) { .kind = PRINT_CSTR, .as.cstr = v }; }
static inline PrintArg xpir_arg_str(Str v) { return (PrintArg) { .kind = PRINT_STR, .as.str = v }; }
static inline PrintArg xpir_arg_ptr(const void* v) { return (PrintArg) { .kind = PRINT_PTR, .as.ptr = v }; }
static inline PrintArg xpir_arg_string(String v) { return xpir_arg_str(xpir_str_from_string(&v)); }

/// Converts a value to a PrintArg based on its type.
/// Other pointer types are printed as addresses.
#define XPIR_ARG(x) _Generic((x), \
    bool: xpir_arg_bool, \
    char: xpir_arg_char, \
    signed char: xpir_arg_i64, \
    short: xpir_arg_i64, \
    int: xpir_arg_i64, \
    long: xpir_arg_i64, \
    long long: xpir_arg_i64, \
    unsigned char: xpir_arg_u64, \
    unsigned short: xpir_arg_u64, \
    unsigned int: xpir_arg_u64, \
    unsigned long: xpir_arg_u64, \
    unsigned long long: xpir_arg_u64, \
    float: xpir_arg_f64, \
    double: xpir_arg_f64, \
    char*: xpir_arg_cstr, \
    const char*: xpir_arg_cstr, \
    Str: xpir_arg_str, \
    String: xpir_arg_string, \
    default: xpir_arg_ptr \
)(x)

// ---------- Macro helpers ----------

/// Counts its arguments (1 to 12).
/// Helper for xpir_print.
#define XPIR_COUNT(...) XPIR_COUNT_(__VA_ARGS__, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define XPIR_COUNT_(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, N, ...) N

/// Joins two tokens after expanding them.
/// Helper for XPIR_MAP.
#define XPIR_CAT(a, b) XPIR_CAT_(a, b)
#define XPIR_CAT_(a, b) a##b

/// Apply XPIR_ARG to a fixed number of arguments.
/// Helpers for XPIR_MAP.
#define XPIR_MAP_1(a) XPIR_ARG(a)
#define XPIR_MAP_2(a, ...) XPIR_ARG(a), XPIR_MAP_1(__VA_ARGS__)
#define XPIR_MAP_3(a, ...) XPIR_ARG(a), XPIR_MAP_2(__VA_ARGS__)
#define XPIR_MAP_4(a, ...) XPIR_ARG(a), XPIR_MAP_3(__VA_ARGS__)
#define XPIR_MAP_5(a, ...) XPIR_ARG(a), XPIR_MAP_4(__VA_ARGS__)
#define XPIR_MAP_6(a, ...) XPIR_ARG(a), XPIR_MAP_5(__VA_ARGS__)
#define XPIR_MAP_7(a, ...) XPIR_ARG(a), XPIR_MAP_6(__VA_ARGS__)
#define XPIR_MAP_8(a, ...) XPIR_ARG(a), XPIR_MAP_7(__VA_ARGS__)
#define XPIR_MAP_9(a, ...) XPIR_ARG(a), XPIR_MAP_8(__VA_ARGS__)
#define XPIR_MAP_10(a, ...) XPIR_ARG(a), XPIR_MAP_9(__VA_ARGS__)
#define XPIR_MAP_11(a, ...) XPIR_ARG(a), XPIR_MAP_10(__VA_ARGS__)
#define XPIR_MAP_12(a, ...) XPIR_ARG(a), XPIR_MAP_11(__VA_ARGS__)

/// Applies XPIR_ARG to each argument.
/// Supports 1 to 12 arguments.
#define XPIR_MAP(...) XPIR_CAT(XPIR_MAP_, XPIR_COUNT(__VA_ARGS__))(__VA_ARGS__)

// ---------- Print ----------

/// Backend of xpir_print and xpir_println, don't call it directly.
/// `args[0]` is the format string, `count` includes it.
void xpir_print_impl(bool newline, size_t count, const PrintArg* args);

/// Prints to stdout, replacing each {} with the next argument (at most 11).
/// Use {{ and }} for braces. Aborts if {} and arguments don't match.
#define xpir_print(...) xpir_print_impl(false, XPIR_COUNT(__VA_ARGS__), (PrintArg[]) { XPIR_MAP(__VA_ARGS__) })

/// Like xpir_print, followed by a newline.
///     xpir_println("{} = {}", "x", 42);
#define xpir_println(...) xpir_print_impl(true, XPIR_COUNT(__VA_ARGS__), (PrintArg[]) { XPIR_MAP(__VA_ARGS__) })

#ifdef XPIR_STRIP_PREFIXES
#define print(...) xpir_print(__VA_ARGS__)
#define println(...) xpir_println(__VA_ARGS__)
#endif
