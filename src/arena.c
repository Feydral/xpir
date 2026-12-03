#include <stdlib.h>

#include "xpir/arena.h"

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
