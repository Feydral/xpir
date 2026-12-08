#include "xpir/map.h"

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, size_t* slots, size_t slot_count, const Allocator* allocator) {
    const Allocator* a = xpir_allocator_or_std(allocator);
    a->free(a->ctx, entries, capacity * entry_size);
    a->free(a->ctx, slots, slot_count * sizeof *slots);
}

size_t xpir_hashmap_probe_(const void* entries, size_t entry_size, const size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*)) {
    size_t mask = slot_count - 1;
    size_t i = hash(key) & mask;

    while (slots[i] != 0) {
        const void* other = (const char*)entries + (slots[i] - 1) * entry_size;
        if (eq(other, key)) {
            break;
        }
        i = (i + 1) & mask;
    }
    return i;
}

