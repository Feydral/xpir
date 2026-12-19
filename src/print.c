#include <stdio.h>

#include "xpir/print.h"

void xpir_print_impl(bool newline, size_t count, const FormatArg* args) {
    String out = xpir_format_impl(count, args);

    fwrite(out.buf, 1, out.len, stdout);

    if (newline) {
        fputc('\n', stdout);
    }

    xpir_string_free(&out);
}
