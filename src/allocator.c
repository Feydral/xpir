#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

#include "xpir/allocator.h"

static void* std_alloc(void*, size_t size, [[maybe_unused]] size_t align) {
    assert(size > 0);
    assert(align <= alignof(max_align_t));

    void* result = malloc(size);
    if (result == nullptr) {
        abort();
    }
    return result;
}

static void* std_realloc(void*, void* ptr, size_t, size_t new_size, [[maybe_unused]] size_t align) {
    assert(new_size > 0);
    assert(align <= alignof(max_align_t));

    void* result = realloc(ptr, new_size);
    if (result == nullptr) {
        abort();
    }
    return result;
}

static void std_free(void*, void* ptr, size_t) {
    free(ptr);
}

static const Allocator std_allocator = { std_alloc, std_realloc, std_free, nullptr };

const Allocator* xpir_allocator_std(void) {
    return &std_allocator;
}
