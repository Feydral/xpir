#define XPIR_STRIP_PREFIXES
#include "xpir/print.h"
#include "xpir/string.h"
#include "xpir/vec.h"

int main(void) {
    String name = string_from_cstr("Feather");
    Str slice = str_slice(str_from_string(&name), 0, 2);
    bool enabled = true;

    println("Hello, {}!", "World");
    println("Value: {}, Enabled: {}", 42, enabled);
    println("String: {}, Slice: {}, Pi: {}", name, slice, 3.14);
    println("Braces: {{}} and a char: {}", (char)'x');

    string_free(&name);

    VEC(int) numbers = VEC_INIT();

    VEC_PUSH(&numbers, 1);
    VEC_PUSH(&numbers, 2);
    VEC_PUSH(&numbers, 3);
    VEC_PUSH(&numbers, 11);
    VEC_PUSH(&numbers, 12);
    VEC_PUSH(&numbers, 13);

    VEC_FOREACH(number, &numbers) {
        println("{}", *number);
    }

    return 0;
}
