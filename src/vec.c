#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "xpir/vec.h"

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size) {
    assert(wanted > *capacity);

    size_t new_capacity = *capacity == 0 ? 4 : *capacity * 2;
    if (new_capacity < wanted) {
        new_capacity = wanted;
    }
    if (elem_size != 0 && new_capacity > SIZE_MAX / elem_size) {
        abort();
    }

    void* result = realloc(data, new_capacity * elem_size);
    if (result == NULL) {
        abort();
    }
    *capacity = new_capacity;
    return result;
}

void* xpir_vec_dup_(const void* src, size_t count, size_t elem_size) {
    if (count == 0) {
        return NULL;
    }
    if (elem_size != 0 && count > SIZE_MAX / elem_size) {
        abort();
    }

    void* result = malloc(count * elem_size);
    if (result == NULL) {
        abort();
    }
    memcpy(result, src, count * elem_size);
    return result;
}
