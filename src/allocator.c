#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

#include "xpir/allocator.h"

static void* std_alloc(void* ctx, size_t size, size_t align) {
    (void) ctx;
    (void) align;
    assert(size > 0);
    assert(align <= _Alignof(max_align_t));

    void* result = malloc(size);
    if (result == NULL) {
        abort();
    }
    return result;
}

static void* std_realloc(void* ctx, void* ptr, size_t old_size, size_t new_size, size_t align) {
    (void) ctx;
    (void) old_size;
    (void) align;
    assert(new_size > 0);
    assert(align <= _Alignof(max_align_t));

    void* result = realloc(ptr, new_size);
    if (result == NULL) {
        abort();
    }
    return result;
}

static void std_free(void* ctx, void* ptr, size_t size) {
    (void) ctx;
    (void) size;
    free(ptr);
}

static const Allocator std_allocator = { std_alloc, std_realloc, std_free, NULL };

const Allocator* xpir_allocator_std(void) {
    return &std_allocator;
}
