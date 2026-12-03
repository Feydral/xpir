#pragma once

#include <stddef.h>

/// Bump allocator with a fixed size. `base` points to `capacity` allocated
/// bytes, of which the first `used` are handed out. Allocating moves `used`
/// forward, nothing is ever freed individually. `base` is NULL when nothing
/// is allocated.
/// Pointers returned by the arena stay valid until the arena is reset or freed.
typedef struct {
    char* base;
    size_t used;
    size_t capacity;
} Arena;