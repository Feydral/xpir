#include "xpir/map.h"

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, size_t* slots, size_t slot_count, const Allocator* allocator) {
    const Allocator* a = xpir_allocator_or_std(allocator);
    a->free(a->ctx, entries, capacity * entry_size);
    a->free(a->ctx, slots, slot_count * sizeof *slots);
}
