#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "xpir/print.h"

[[noreturn]] static void fail(const char* message) {
    fprintf(stderr, "xpir print error: %s\n", message);
    abort();
}

static void write_arg(String* out, const FormatArg* arg) {
    switch (arg->kind) {
        case FORMAT_ARG_BOOL:
            xpir_string_push(out, xpir_str_from_cstr(arg->as.b ? "true" : "false"));
            break;
        case FORMAT_ARG_CHAR:
            xpir_string_push_char(out, arg->as.c);
            break;
        case FORMAT_ARG_I64:
            xpir_string_pushf(out, "%" PRId64, arg->as.i);
            break;
        case FORMAT_ARG_U64:
            xpir_string_pushf(out, "%" PRIu64, arg->as.u);
            break;
        case FORMAT_ARG_F64:
            xpir_string_pushf(out, "%g", arg->as.f);
            break;
        case FORMAT_ARG_CSTR:
            xpir_string_push(out, xpir_str_from_cstr(arg->as.cstr ? arg->as.cstr : "(null)"));
            break;
        case FORMAT_ARG_STR:
            xpir_string_push(out, arg->as.str);
            break;
        case FORMAT_ARG_PTR:
            xpir_string_pushf(out, "%p", arg->as.ptr);
            break;
    }
}

String xpir_format_impl(size_t count, const FormatArg* args) {
    Str format;
    if (args[0].kind == FORMAT_ARG_CSTR) {
        format = xpir_str_from_cstr(args[0].as.cstr);
    } else if (args[0].kind == FORMAT_ARG_STR) {
        format = args[0].as.str;
    } else {
        fail("the first argument must be a format string");
    }

    String out = xpir_string_new();
    size_t next = 1;

    for (size_t i = 0; i < format.len; i++) {
        char c = format.ptr[i];
        char following = (i + 1 < format.len) ? format.ptr[i + 1] : '\0';

        if (c == '{' && following == '{') {
            xpir_string_push_char(&out, '{');
            i++;
        } else if (c == '}' && following == '}') {
            xpir_string_push_char(&out, '}');
            i++;
        } else if (c == '{' && following == '}') {
            if (next >= count) {
                fail("more {} than arguments");
            }
            write_arg(&out, &args[next]);
            next++;
            i++;
        } else if (c == '{' || c == '}') {
            fail("unmatched brace, use {{ and }} for literal braces");
        } else {
            xpir_string_push_char(&out, c);
        }
    }

    if (next != count) {
        fail("more arguments than {}");
    }

    return out;
}
