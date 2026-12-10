#define XPIR_STRIP_PREFIXES
#include "xpir/map.h"
#include "xpir/print.h"

static void count_words(void) {
    hashmap(Str, int) counts = hashmap_init(hash_str, eq_str);
    Str text = STR("the cat and the dog and the bird");

    while (!str_is_empty(text)) {
        Str word = str_chop_by_char(&text, ' ');
        hashmap_insert(&counts, word, hashmap_get_or(&counts, word, 0) + 1);
    }

    hashmap_foreach(e, &counts) println("{}: {}", e->key, e->value);
    println("the: {}", hashmap_at(&counts, STR("the")));
    println("fish: {}", hashmap_get_or(&counts, STR("fish"), 0));

    hashmap_free(&counts);
}

static void lookup_ids(void) {
    hashmap(int, Str) names = hashmap_init(hash_u32, eq_u32);
    println("empty: {}", hashmap_is_empty(&names));

    hashmap_insert(&names, 1, STR("alice"));
    hashmap_insert(&names, 2, STR("bob"));
    hashmap_insert(&names, 3, STR("carol"));

    for (int id = 0; id <= 4; id++) {
        if (hashmap_contains(&names, id)) {
            println("{} -> {}", id, hashmap_at(&names, id));
        } else {
            println("{} -> unknown", id);
        }
    }

    hashmap_at(&names, 2) = STR("bobby");
    hashmap_remove(&names, 1);
    println("2 -> {}, len {}", hashmap_at(&names, 2), names.len);

    hashmap_clear(&names);
    println("after clear: empty {}, contains 3 {}", hashmap_is_empty(&names), hashmap_contains(&names, 3));

    hashmap_insert(&names, 7, STR("dave"));
    println("reused: 7 -> {}", hashmap_at(&names, 7));

    hashmap_free(&names);
}

static void owned_keys(void) {
    hashmap(String, double) prices = hashmap_init(hash_string, eq_string);

    hashmap_insert(&prices, string_from(STR("apple")), 0.5);
    hashmap_insert(&prices, string_from(STR("pear")), 0.8);

    String key = string_from(STR("apple"));
    println("apple: {}", hashmap_get_or(&prices, key, -1.0));
    string_free(&key);

    hashmap_free_each(e, &prices) {
        string_free(&e->key);
    }
}

int main(void) {
    count_words();
    lookup_ids();
    owned_keys();
    return 0;
}