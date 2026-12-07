#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "xpir/vec.h"

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size, size_t align, const Allocator* allocator) {
    assert(wanted > *capacity);
    assert(elem_size > 0);

    size_t new_capacity = *capacity == 0 ? 4 : *capacity * 2;
    if (new_capacity < wanted) {
        new_capacity = wanted;
    }
    if (new_capacity > SIZE_MAX / elem_size) {
        abort();
    }

    const Allocator* a = xpir_allocator_or_std(allocator);
    void* result = a->realloc(a->ctx, data, *capacity * elem_size, new_capacity * elem_size, align);
    *capacity = new_capacity;
    return result;
}

void* xpir_vec_dup_(const void* src, size_t count, size_t elem_size, size_t align, const Allocator* allocator) {
    if (count == 0) {
        return nullptr;
    }
    if (elem_size != 0 && count > SIZE_MAX / elem_size) {
        abort();
    }

    const Allocator* a = xpir_allocator_or_std(allocator);
    void* result = a->alloc(a->ctx, count * elem_size, align);
    memcpy(result, src, count * elem_size);
    return result;
}

void xpir_vec_release_(void* data, size_t capacity, size_t elem_size, const Allocator* allocator) {
    const Allocator* a = xpir_allocator_or_std(allocator);
    a->free(a->ctx, data, capacity * elem_size);
}
