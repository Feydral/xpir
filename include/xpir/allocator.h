#pragma once

#include <stddef.h>

/// Allocates `size` bytes aligned to `align` (a power of two).
/// `size` is greater than 0. The memory is NOT initialized.
/// Never returns nullptr: aborts if the memory cannot be provided.
typedef void* (*XpirAllocFn)(void* ctx, size_t size, size_t align);

/// Resizes a block from `old_size` to `new_size` bytes and returns the new
/// block, which may be at a different address. The first
/// min(old_size, new_size) bytes are kept. `new_size` is greater than 0.
/// If `ptr` is nullptr, `old_size` is 0 and it works like XpirAllocFn.
/// `old_size` and `align` must match the earlier allocation.
/// Never returns nullptr: aborts if the memory cannot be provided.
typedef void* (*XpirReallocFn)(void* ctx, void* ptr, size_t old_size, size_t new_size, size_t align);

/// Gives a block back. `ptr` may be nullptr (does nothing). `size` must match
/// the size of the allocation. An arena ignores it and keeps the memory
/// until it is reset or freed.
typedef void (*XpirFreeFn)(void* ctx, void* ptr, size_t size);

/// Interface for anything that hands out memory (malloc, an arena, ...).
/// `ctx` is passed as the first argument to every function, so one set of
/// functions can serve several instances (e.g. several arenas).
typedef struct {
    XpirAllocFn alloc;
    XpirReallocFn realloc;
    XpirFreeFn free;
    void* ctx;
} Allocator;

/// Returns the allocator backed by malloc, realloc and free.
/// It is shared and read-only, never free or change it.
/// Allocators are always passed as `const Allocator*`.
const Allocator* xpir_allocator_std(void);

/// Returns `allocator`, or the standard allocator if it is nullptr.
/// Used by Vec and String, where nullptr means "use malloc".
static inline const Allocator* xpir_allocator_or_std(const Allocator* allocator) {
    return allocator != nullptr ? allocator : xpir_allocator_std();
}

#ifdef XPIR_STRIP_PREFIXES
#define allocator_std xpir_allocator_std
#endif