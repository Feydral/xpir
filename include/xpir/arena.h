#pragma once

#include <stddef.h>

#include "xpir/allocator.h"

/// Bump allocator of fixed size: `used` of `capacity` bytes at `base` are taken.
/// Pointers stay valid until the arena is rewound past them, reset or freed.
typedef struct {
    char* base;
    size_t used;
    size_t capacity;
} Arena;

/// A remembered position in an arena.
/// See xpir_arena_mark and xpir_arena_rewind.
typedef struct {
    size_t used;
} ArenaMark;

// ---------- Arena ----------

/// Creates an arena of `capacity` bytes (0 allocates nothing). Aborts on failure.
/// The caller must call xpir_arena_free.
[[nodiscard]] Arena xpir_arena_new(size_t capacity);

/// Frees the memory and empties the arena, calling it twice is harmless.
/// All pointers handed out become invalid.
void xpir_arena_free(Arena* arena);

/// Returns `size` uninitialized bytes aligned to `align` (power of two, asserts).
/// Returns nullptr if `size` is 0, aborts if the arena is full.
void* xpir_arena_alloc(Arena* arena, size_t size, size_t align);

/// Marks the whole arena as unused and keeps its memory.
/// All pointers handed out become invalid.
void xpir_arena_reset(Arena* arena);

/// Allocates one uninitialized `T` and returns a `T*`. Aborts if the arena is full.
///     Node* node = xpir_arena_new_item(&arena, Node);
#define xpir_arena_new_item(arena, T) ((T*) xpir_arena_alloc((arena), sizeof(T), alignof(T)))

void* xpir_arena_alloc_array_(Arena* arena, size_t elem_size, size_t count, size_t align);

/// Allocates `n` uninitialized `T`, nullptr if `n` is 0. Aborts if it does not fit.
///     int* values = xpir_arena_new_array(&arena, int, 100);
#define xpir_arena_new_array(arena, T, n) ((T*) xpir_arena_alloc_array_((arena), sizeof(T), (n), alignof(T)))

// ---------- ArenaMark ----------

/// Returns the current position of the arena. Does not allocate.
/// Pass it to xpir_arena_rewind later.
ArenaMark xpir_arena_mark(const Arena* arena);

/// Gives back everything allocated after `mark`, which must be from this arena.
/// Newer marks become invalid. Asserts if `mark` is past the current position.
void xpir_arena_rewind(Arena* arena, ArenaMark mark);

// ---------- Allocator ----------

/// Returns an allocator using `arena`, which must stay at the same address.
/// Keep both alive while in use. Freeing through it does nothing.
Allocator xpir_arena_allocator(Arena* arena);

#ifdef XPIR_STRIP_PREFIXES
// ---------- Arena ----------
#define arena_new xpir_arena_new
#define arena_free xpir_arena_free
#define arena_alloc xpir_arena_alloc
#define arena_reset xpir_arena_reset
#define arena_new_item(arena, T) xpir_arena_new_item(arena, T)
#define arena_new_array(arena, T, n) xpir_arena_new_array(arena, T, n)

// ---------- ArenaMark ----------
#define arena_mark xpir_arena_mark
#define arena_rewind xpir_arena_rewind

// ---------- Allocator ----------
#define arena_allocator xpir_arena_allocator
#endif
