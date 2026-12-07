#pragma once

#include <stddef.h>

// ---------- Allocator ----------

/// Returns `size` (> 0) uninitialized bytes aligned to `align` (a power of two).
/// Never returns nullptr, aborts on failure.
typedef void* (*XpirAllocFn)(void* ctx, size_t size, size_t align);

/// Resizes a block, keeping its contents. `ptr` may be nullptr (`old_size` 0).
/// `new_size` > 0. Never returns nullptr, aborts on failure.
typedef void* (*XpirReallocFn)(void* ctx, void* ptr, size_t old_size, size_t new_size, size_t align);

/// Gives back a block of `size` bytes. `ptr` may be nullptr.
/// An allocator may ignore the call, as the arena does.
typedef void (*XpirFreeFn)(void* ctx, void* ptr, size_t size);

/// Interface for anything that hands out memory (malloc, an arena, ...).
/// `ctx` is passed as the first argument to all three functions.
typedef struct {
    XpirAllocFn alloc;
    XpirReallocFn realloc;
    XpirFreeFn free;
    void* ctx;
} Allocator;

/// The shared allocator backed by malloc, realloc and free. Never modify it.
/// Supports alignments up to alignof(max_align_t) (asserts).
const Allocator* xpir_allocator_std(void);

/// Returns `allocator`, or the standard allocator if it is nullptr.
/// Used by vec and String.
static inline const Allocator* xpir_allocator_or_std(const Allocator* allocator) {
    return allocator != nullptr ? allocator : xpir_allocator_std();
}

#ifdef XPIR_STRIP_PREFIXES
#define allocator_std xpir_allocator_std
#endif
