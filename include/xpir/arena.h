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

/// Creates an arena with room for `capacity` bytes. Allocates once, up front.
/// With a capacity of 0 nothing is allocated.
/// The caller owns the result and must call xpir_arena_free.
/// Aborts if the memory cannot be allocated.
Arena xpir_arena_new(size_t capacity);
