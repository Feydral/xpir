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

    vec(int) numbers = vec_init();

    vec_push(&numbers, 1);
    vec_push(&numbers, 2);
    vec_push(&numbers, 3);
    vec_push(&numbers, 11);
    vec_push(&numbers, 12);
    vec_push(&numbers, 13);

    println("vec[2]: {}", vec_at(&numbers, 2));
    println("Pop value: {}", vec_pop(&numbers));
    println("Is empty: {}", (bool)vec_is_empty(&numbers));

    vec_foreach(number, &numbers) {
        println("{}", *number);
    }

    vec_free(&numbers);

    return 0;
}
