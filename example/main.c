#define XPIR_STRIP_PREFIXES
#include "xpir/print.h"
#include "xpir/string.h"
#include "xpir/vec.h"
#include "xpir/arena.h"

typedef vec(int) IntVec;
typedef vec(Str) StrVec;
typedef vec(String) StringVec;

static IntVec parse_ints(Str text) {
    IntVec out = vec_init();
    while (!str_is_empty(text)) {
        Str part = str_trim(str_chop_by_char(&text, ','));
        int n;
        if (str_to_int(part, &n)) vec_push(&out, n);
        else println("skipping '{}'", part);
    }
    return out;
}

static StrVec split_words(Str text) {
    StrVec words = vec_init();
    while (!str_is_empty(text)) {
        Str word = str_chop_by_char(&text, ' ');
        if (!str_is_empty(word)) vec_push(&words, word);
    }
    return words;
}

static String join(const StrVec* parts, Str sep) {
    String out = string_new();
    for (size_t i = 0; i < parts->len; i++) {
        if (i > 0) string_push(&out, sep);
        string_push(&out, vec_at(parts, i));
    }
    return out;
}

int main(void) {
    String name = string_from_cstr("Feather");
    Str slice = str_slice(str_from_string(&name), 0, 2);
    bool enabled = true;

    println("Hello, {}!", "World");
    println("Value: {}, Enabled: {}", 42, enabled);
    println("String: {}, Slice: {}, Pi: {}", name, slice, 3.14);
    println("Braces: {{}} and a char: {}", (char)'x');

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
    vec_foreach(number, &numbers) println("{}", *number);
    vec_free(&numbers);

    IntVec parsed = parse_ints(str_from_cstr("10, 20, x, 30"));
    print("parsed:");
    vec_foreach(n, &parsed) print(" {}", *n);
    println("");
    vec_free(&parsed);

    String text = string_from_cstr("the quick brown fox");
    StrVec words = split_words(str_from_string(&text));
    String joined = join(&words, str_from_cstr("-"));
    println("{} words, joined: {}", words.len, joined);
    string_free(&joined);
    vec_free(&words);
    string_free(&text);

    StringVec names = vec_init();
    vec_push(&names, name);
    vec_push(&names, string_from_cstr("Ice"));
    vec_foreach(item, &names) println("name: {}", *item);
    vec_foreach(item, &names) string_free(item);
    vec_free(&names);

    return 0;
}