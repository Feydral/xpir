#pragma once

#include <stddef.h>

#include "xpir/allocator.h"

/// Hash map from `K` to `V`. nullptr as `allocator` means malloc, so `= {}` is an empty map.
/// `K` and `V` must each be a single name, like `T` in xpir_vec.
#define xpir_hashmap(K, V) struct xpir_hashmap_##K##_##V { \
    struct xpir_hashmap_entry_##K##_##V { K key; V value; }* entries; \
    size_t len; \
    size_t capacity; \
    size_t* slots; \
    size_t slot_count; \
    const Allocator* allocator; \
}

/// Initializer for an empty map using `allocator`, which must outlive the map.
/// Outside a declaration, add a cast: m = (xpir_hashmap(Str, int)) xpir_hashmap_init_in(&a);
#define xpir_hashmap_init_in(allocator) { nullptr, 0, 0, nullptr, 0, (allocator) }

/// Frees the memory and empties the map. It keeps its allocator and can be reused.
/// Does not free what the keys and values own.
#define xpir_hashmap_free(m) ((void)( \
    xpir_hashmap_release_((m)->entries, (m)->capacity, sizeof *(m)->entries, (m)->slots, (m)->slot_count, (m)->allocator), \
    (m)->entries = nullptr, (m)->len = 0, (m)->capacity = 0, \
    (m)->slots = nullptr, (m)->slot_count = 0))

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, size_t* slots, size_t slot_count, const Allocator* allocator);

#ifdef XPIR_STRIP_PREFIXES
#define hashmap(K, V) xpir_hashmap(K, V)
#define hashmap_init_in(allocator) xpir_hashmap_init_in(allocator)
#define hashmap_free(m) xpir_hashmap_free(m)
#endif
