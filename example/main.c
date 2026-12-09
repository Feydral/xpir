#define XPIR_STRIP_PREFIXES
#include "xpir/map.h"
#include "xpir/print.h"

int main(void) {
    hashmap(Str, int) ages = hashmap_init(hash_str, eq_str);

    hashmap_insert(&ages, STR("alice"), 30);
    hashmap_insert(&ages, STR("bob"), 25);
    hashmap_insert(&ages, STR("alice"), 31);

    int* alice = hashmap_get(&ages, STR("alice"));
    println("alice: {}", *alice);

    if (hashmap_get(&ages, STR("carol")) == nullptr) {
        println("no carol");
    }

    hashmap_remove(&ages, STR("bob"));
    hashmap_foreach(item, &ages) println("{}: {} ({} left)", item->key, item->value, ages.len);

    hashmap_free(&ages);
    return 0;
}
