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

#ifdef XPIR_STRIP_PREFIXES
#define hashmap(K, V) xpir_hashmap(K, V)
#endif
