#pragma once

#include <stddef.h>

#include "xpir/allocator.h"

/// Bump allocator with a fixed size. `base` points to `capacity` allocated
/// bytes, of which the first `used` are handed out. Allocating moves `used`
/// forward, nothing is ever freed individually. `base` is nullptr when nothing
/// is allocated.
/// Pointers returned by the arena stay valid until the arena is reset or freed.
typedef struct {
    char* base;
    size_t used;
    size_t capacity;
} Arena;

/// Remembers a position in an arena, see xpir_arena_mark.
typedef struct {
    size_t used;
} ArenaMark;

// ---------- Arena ----------

/// Creates an arena with room for `capacity` bytes. Allocates once, up front.
/// With a capacity of 0 nothing is allocated.
/// The caller owns the result and must call xpir_arena_free.
/// Aborts if the memory cannot be allocated.
[[nodiscard]] Arena xpir_arena_new(size_t capacity);

/// Frees the arena's memory and resets it to empty.
/// All pointers handed out by the arena become invalid.
/// Calling it twice on the same arena is harmless.
void xpir_arena_free(Arena* arena);

/// Hands out `size` bytes aligned to `align`. `align` must be a power of two
/// (asserts). The memory is NOT initialized.
/// Returns nullptr if `size` is 0. Aborts if the arena does not have enough room left.
/// The pointer stays valid until the arena is reset or freed.
void* xpir_arena_alloc(Arena* arena, size_t size, size_t align);

/// Sets `used` back to 0, so the whole memory can be handed out again.
/// Keeps the allocated memory.
/// All pointers handed out before become invalid.
void xpir_arena_reset(Arena* arena);

/// Allocates space for one `T` in the arena and returns a `T*`.
/// Size and alignment are taken from the type. The memory is NOT initialized.
/// Aborts if the arena does not have enough room left (see xpir_arena_alloc).
///     Node* node = xpir_arena_new_item(&arena, Node);
#define xpir_arena_new_item(arena, T) ((T*) xpir_arena_alloc((arena), sizeof(T), alignof(T)))

void* xpir_arena_alloc_array_(Arena* arena, size_t elem_size, size_t count, size_t align);

/// Allocates space for `n` consecutive `T` in the arena and returns a `T*`.
/// Size and alignment are taken from the type. The memory is NOT initialized.
/// Returns nullptr if `n` is 0. Aborts if `n * sizeof(T)` overflows or if the
/// arena does not have enough room left (see xpir_arena_alloc).
///     int* values = xpir_arena_new_array(&arena, int, 100);
#define xpir_arena_new_array(arena, T, n) ((T*) xpir_arena_alloc_array_((arena), sizeof(T), (n), alignof(T)))

// -------- ArenaMark --------

/// Remembers the current position of the arena. Does not allocate.
/// Pass it to xpir_arena_rewind to give back everything allocated after it.
ArenaMark xpir_arena_mark(const Arena* arena);

/// Sets the arena back to `mark`. Everything allocated after the mark is
/// freed at once, everything allocated before it stays valid.
/// `mark` must come from the same arena and must not be newer than the
/// current position (asserts). Rewinding to a mark makes all newer marks invalid.
void xpir_arena_rewind(Arena* arena, ArenaMark mark);

// -------- Allocator --------

/// Returns an allocator that hands out memory from `arena`.
/// The caller owns the returned struct and must keep it alive as long as
/// anything uses it. `arena` must stay at the same address and must outlive
/// the allocator (the allocator points to the Arena struct, not a copy).
/// Freeing through it does nothing, memory comes back with
/// xpir_arena_reset, xpir_arena_rewind or xpir_arena_free.
Allocator xpir_arena_allocator(Arena* arena);

#ifdef XPIR_STRIP_PREFIXES
// ---------- Arena ----------
#define arena_new xpir_arena_new
#define arena_free xpir_arena_free
#define arena_alloc xpir_arena_alloc
#define arena_reset xpir_arena_reset
#define arena_new_item(arena, T) xpir_arena_new_item(arena, T)
#define arena_new_array(arena, T, n) xpir_arena_new_array(arena, T, n)

// -------- ArenaMark --------
#define arena_mark xpir_arena_mark
#define arena_rewind xpir_arena_rewind

// -------- Allocator --------
#define arena_allocator xpir_arena_allocator
#endif
