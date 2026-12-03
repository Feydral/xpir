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

/// Frees the arena's memory and resets it to empty.
/// All pointers handed out by the arena become invalid.
/// Calling it twice on the same arena is harmless.
void xpir_arena_free(Arena* arena);

/// Hands out `size` bytes aligned to `align`. `align` must be a power of two
/// (asserts). The memory is NOT initialized.
/// Returns NULL if `size` is 0. Aborts if the arena does not have enough room left.
/// The pointer stays valid until the arena is reset or freed.
void* xpir_arena_alloc(Arena* arena, size_t size, size_t align);

/// Sets `used` back to 0, so the whole memory can be handed out again.
/// Keeps the allocated memory.
/// All pointers handed out before become invalid.
void xpir_arena_reset(Arena* arena);

#ifdef XPIR_STRIP_PREFIXES
#define arena_new xpir_arena_new
#define arena_free xpir_arena_free
#define arena_alloc xpir_arena_alloc
#define arena_reset xpir_arena_reset
#endif
