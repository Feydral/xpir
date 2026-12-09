#define XPIR_STRIP_PREFIXES
#include "xpir/map.h"
#include "xpir/print.h"

int main(void) {
    hashmap(Str, int) ages = hashmap_init(hash_str, eq_str);

    hashmap_insert(&ages, str_from_cstr("alice"), 30);
    hashmap_insert(&ages, str_from_cstr("bob"), 25);
    hashmap_insert(&ages, str_from_cstr("alice"), 31);

    int* alice = hashmap_get(&ages, str_from_cstr("alice"));
    println("alice: {}", *alice);

    if (hashmap_get(&ages, str_from_cstr("carol")) == nullptr) {
        println("no carol");
    }

    hashmap_remove(&ages, str_from_cstr("bob"));
    hashmap_foreach(item, &ages) println("{}: {} ({} left)", item->key, item->value, ages.len);

    hashmap_free(&ages);
    return 0;
}
