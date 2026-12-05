#pragma once

#include <stddef.h>

/// Allocates `size` bytes aligned to `align` (a power of two).
/// `size` is greater than 0. The memory is NOT initialized.
/// Never returns NULL: aborts if the memory cannot be provided.
typedef void* (*XpirAllocFn)(void* ctx, size_t size, size_t align);

/// Interface for anything that hands out memory (malloc, an arena, ...).
/// `ctx` is passed as the first argument to every function, so one set of
/// functions can serve several instances (e.g. several arenas).
typedef struct {
    XpirAllocFn alloc;
    void* ctx;
} Allocator;