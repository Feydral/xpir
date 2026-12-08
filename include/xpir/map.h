#pragma once

#include <stddef.h>

#include "xpir/allocator.h"

/// Hash map from `K` to `V`. Create it with xpir_hashmap_init or xpir_hashmap_init_in.
/// `K` and `V` must each be a single name, like `T` in xpir_vec.
#define xpir_hashmap(K, V) struct xpir_hashmap_##K##_##V { \
    struct xpir_hashmap_entry_##K##_##V { K key; V value; }* entries; \
    size_t len; \
    size_t capacity; \
    size_t* slots; \
    size_t slot_count; \
    const Allocator* allocator; \
    size_t (*hash)(const void* key); \
    bool (*eq)(const void* a, const void* b); \
}

/// Initializer for an empty map using malloc. `hash` and `eq` work on pointers to keys.
#define xpir_hashmap_init(hash, eq) xpir_hashmap_init_in((hash), (eq), nullptr)

/// Like xpir_hashmap_init, but memory comes from `allocator`, which must outlive the map.
#define xpir_hashmap_init_in(hash, eq, allocator) { nullptr, 0, 0, nullptr, 0, (allocator), (hash), (eq) }

/// Frees the memory and empties the map. It keeps its allocator and can be reused.
/// Does not free what the keys and values own.
#define xpir_hashmap_free(m) ((void)( \
    xpir_hashmap_release_((m)->entries, (m)->capacity, sizeof *(m)->entries, (m)->slots, (m)->slot_count, (m)->allocator), \
    (m)->entries = nullptr, (m)->len = 0, (m)->capacity = 0, \
    (m)->slots = nullptr, (m)->slot_count = 0))

/// Returns a pointer to the value of `key_`, or nullptr if it is not there.
#define xpir_hashmap_get(m, key_) ((typeof(&(m)->entries->value)) xpir_hashmap_get_( \
    (m)->entries, sizeof *(m)->entries, offsetof(typeof(*(m)->entries), value), (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq))

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, size_t* slots, size_t slot_count, const Allocator* allocator);
size_t xpir_hashmap_probe_(const void* entries, size_t entry_size, const size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*));
void* xpir_hashmap_get_(void* entries, size_t entry_size, size_t value_offset, const size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*));

#ifdef XPIR_STRIP_PREFIXES
#define hashmap(K, V) xpir_hashmap(K, V)
#define hashmap_init(hash, eq) xpir_hashmap_init(hash, eq)
#define hashmap_init_in(hash, eq, allocator) xpir_hashmap_init_in(hash, eq, allocator)
#define hashmap_free(m) xpir_hashmap_free(m)
#define hashmap_get(m, key) xpir_hashmap_get(m, key)
#endif
