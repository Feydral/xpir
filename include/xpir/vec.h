#pragma once

#include <stddef.h>
#include <assert.h>
#include <stdlib.h>
#include <stdbool.h>

/// Growable array of `T`. `data` points to `capacity` allocated elements, of
/// which the first `len` are used. `data` is NULL when nothing is allocated.
/// Each use creates a new type, so typedef it once (typedef xpir_vec(int) IntVec;).
/// All operations take a pointer to the vec.
#define xpir_vec(T) struct { T* data; size_t len; size_t capacity; }

/// Creates an empty vec. Allocates nothing.
/// Only valid in a declaration: IntVec v = xpir_vec_init();
#define xpir_vec_init() { NULL, 0, 0 }

/// Ensures room for at least `n` elements. Does nothing if there is already
/// enough. May reallocate, which invalidates pointers into the vec.
#define xpir_vec_reserve(v, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (v)->capacity) { \
        (v)->data = xpir_vec_grow_((v)->data, &(v)->capacity, xpir_want_, sizeof *(v)->data); \
    } \
} while (0)

/// Appends `item` at the end. Grows the vec if it is full (see xpir_vec_reserve).
#define xpir_vec_push(v, item) do { \
    xpir_vec_reserve((v), (v)->len + 1); \
    (v)->data[(v)->len] = (item); \
    (v)->len++; \
} while (0)

/// Removes the last element and returns it. The vec must not be empty (asserts).
/// Keeps the allocated memory. Cast to (void) to discard the value.
#define xpir_vec_pop(v) (assert((v)->len > 0), (v)->data[--(v)->len])

/// Returns the element at `i`. `i` must be < `len` (asserts).
/// Can be assigned to: xpir_vec_at(&v, 2) = 5;
#define xpir_vec_at(v, i) ((v)->data[xpir_vec_check_((i), (v)->len)])

/// Returns true if the vec has no elements.
#define xpir_vec_is_empty(v) ((v)->len == 0)

/// Sets the length to 0. Keeps the allocated memory.
/// Does not free what the elements own.
#define xpir_vec_clear(v) ((v)->len = 0)

/// Loops over all elements. `it` is a pointer to the current element, so
/// elements can be changed through it. Don't push inside the loop.
/// Needs `__typeof__` (GCC, Clang).
#define xpir_vec_foreach(it, v) for (__typeof__(*(v)->data)* it = (v)->data; it && it < (v)->data + (v)->len; it++)

/// Frees the memory and resets the vec to empty. The vec can be used again.
/// Calling it twice is harmless. Does not free what the elements own.
#define xpir_vec_free(v) do { \
    free((v)->data); \
    (v)->data = NULL; \
    (v)->len = 0; \
    (v)->capacity = 0; \
} while (0)

/// Returns the first element. The vec must not be empty (asserts).
/// Can be assigned to: xpir_vec_first(&v) = 5;
#define xpir_vec_first(v) xpir_vec_at((v), 0)

/// Returns the last element. The vec must not be empty (asserts).
/// Can be assigned to: xpir_vec_last(&v) = 5;
#define xpir_vec_last(v) xpir_vec_at((v), (v)->len - 1)

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size);

static inline size_t xpir_vec_check_(size_t i, size_t len) {
    assert(i < len);
    (void)len;
    return i;
}

#ifdef XPIR_STRIP_PREFIXES
#define vec(T) xpir_vec(T)
#define vec_init() xpir_vec_init()
#define vec_reserve(v, n) xpir_vec_reserve(v, n)
#define vec_push(v, item) xpir_vec_push(v, item)
#define vec_pop(v) xpir_vec_pop(v)
#define vec_at(v, i) xpir_vec_at(v, i)
#define vec_is_empty(v) xpir_vec_is_empty(v)
#define vec_clear(v) xpir_vec_clear(v)
#define vec_foreach(it, v) xpir_vec_foreach(it, v)
#define vec_free(v) xpir_vec_free(v)
#define vec_first(v) xpir_vec_first(v)
#define vec_last(v) xpir_vec_last(v)
#endif