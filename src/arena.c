#include <stdlib.h>
#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "xpir/arena.h"

// ---------- Arena ----------

Arena xpir_arena_new(size_t capacity) {
    Arena arena = { NULL, 0, capacity };
    if (capacity == 0) {
        return arena;
    }

    arena.base = malloc(capacity);
    if (arena.base == NULL) {
        abort();
    }
    return arena;
}

void xpir_arena_free(Arena* arena) {
    free(arena->base);
    *arena = (Arena) { NULL, 0, 0 };
}

void* xpir_arena_alloc(Arena* arena, size_t size, size_t align) {
    assert(align != 0 && (align & (align - 1)) == 0);
    if (size == 0) {
        return NULL;
    }

    uintptr_t address = (uintptr_t) arena->base + arena->used;
    size_t padding = (size_t) ((0 - address) & (align - 1));
    size_t remaining = arena->capacity - arena->used;

    if (padding > remaining || size > remaining - padding) {
        abort();
    }

    size_t offset = arena->used + padding;
    arena->used = offset + size;
    return arena->base + offset;
}

void xpir_arena_reset(Arena* arena) {
    arena->used = 0;
}

void* xpir_arena_alloc_array_(Arena* arena, size_t elem_size, size_t count, size_t align) {
    if (elem_size != 0 && count > SIZE_MAX / elem_size) {
        abort();
    }
    return xpir_arena_alloc(arena, elem_size * count, align);
}

// -------- ArenaMark --------

ArenaMark xpir_arena_mark(const Arena* arena) {
    return (ArenaMark) { arena->used };
}

void xpir_arena_rewind(Arena* arena, ArenaMark mark) {
    assert(mark.used <= arena->used);
    arena->used = mark.used;
}

// -------- Allocator --------

static void* arena_alloc_fn(void* ctx, size_t size, size_t align) {
    assert(size > 0);
    return xpir_arena_alloc((Arena*) ctx, size, align);
}

static void* arena_realloc_fn(void* ctx, void* ptr, size_t old_size, size_t new_size, size_t align) {
    Arena* arena = ctx;
    assert(new_size > 0);
    if (ptr == NULL) {
        return xpir_arena_alloc(arena, new_size, align);
    }
    if (new_size <= old_size) {
        return ptr;
    }

    size_t extra = new_size - old_size;
    if ((char*) ptr + old_size == arena->base + arena->used && extra <= arena->capacity - arena->used) {
        arena->used += extra;
        return ptr;
    }

    void* result = xpir_arena_alloc(arena, new_size, align);
    memcpy(result, ptr, old_size);
    return result;
}

static void arena_free_fn(void* ctx, void* ptr, size_t size) {
    (void) ctx;
    (void) ptr;
    (void) size;
}

Allocator xpir_arena_allocator(Arena* arena) {
    return (Allocator) { arena_alloc_fn, arena_realloc_fn, arena_free_fn, arena };
}
