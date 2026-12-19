#pragma once

#include "xpir/format.h"

/// Prints a formatted string to stdout.
void xpir_print_impl(bool newline, size_t count, const FormatArg* args);

/// Prints to stdout, replacing each {} with the next argument.
#define xpir_print(...) xpir_print_impl(false, XPIR_COUNT(__VA_ARGS__), (FormatArg[]) { XPIR_MAP(__VA_ARGS__) })

/// Like xpir_print, followed by a newline.
#define xpir_println(...) xpir_print_impl(true, XPIR_COUNT(__VA_ARGS__), (FormatArg[]) { XPIR_MAP(__VA_ARGS__) })

#ifdef XPIR_STRIP_PREFIXES
#define print(...) xpir_print(__VA_ARGS__)
#define println(...) xpir_println(__VA_ARGS__)
#endif
