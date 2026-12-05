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
