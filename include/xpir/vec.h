#pragma once

#include <stddef.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/// Growable array of `T`. `data` points to `capacity` allocated elements, of
/// which the first `len` are used. `data` is NULL when nothing is allocated.
/// Each use creates a new type, so typedef it once (typedef xpir_vec(int) IntVec;).
/// All operations take a pointer to the vec.
#define xpir_vec(T) struct { T* data; size_t len; size_t capacity; }

/// Creates an empty vec. Allocates nothing.
/// Only valid in a declaration: IntVec v = xpir_vec_init();
#define xpir_vec_init() { NULL, 0, 0 }

#define XPIR_VEC_ELEM_(VecType) __typeof__(*((VecType*)0)->data)
#define XPIR_VEC_LEN_(VecType, ...) (sizeof((XPIR_VEC_ELEM_(VecType)[]){ __VA_ARGS__ }) / sizeof(XPIR_VEC_ELEM_(VecType)))

/// Creates a vec from the given values: xpir_vec_from(IntVec, 1, 2, 3).
/// `VecType` must be a typedef'd vec type. Needs at least one value.
/// The caller owns the result and must call xpir_vec_free.
#define xpir_vec_from(VecType, ...) ((VecType){ \
    xpir_vec_dup_((XPIR_VEC_ELEM_(VecType)[]){ __VA_ARGS__ }, XPIR_VEC_LEN_(VecType, __VA_ARGS__), sizeof(XPIR_VEC_ELEM_(VecType))), \
    XPIR_VEC_LEN_(VecType, __VA_ARGS__), \
    XPIR_VEC_LEN_(VecType, __VA_ARGS__) })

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

/// Calls `fn(&element)` for every element, then frees the vec.
/// For elements that own memory: xpir_vec_free_each(&names, xpir_string_free);
#define xpir_vec_free_each(v, fn) do { \
    for (size_t xpir_i_ = 0; xpir_i_ < (v)->len; xpir_i_++) { \
        fn(&(v)->data[xpir_i_]); \
    } \
    xpir_vec_free(v); \
} while (0)

/// Returns the first element. The vec must not be empty (asserts).
/// Can be assigned to: xpir_vec_first(&v) = 5;
#define xpir_vec_first(v) xpir_vec_at((v), 0)

/// Returns the last element. The vec must not be empty (asserts).
/// Can be assigned to: xpir_vec_last(&v) = 5;
#define xpir_vec_last(v) xpir_vec_at((v), (v)->len - 1)

/// Inserts `item` at index `i` (0..len), shifting the following elements up.
/// May reallocate. `item` must not refer to elements of the same vec.
#define xpir_vec_insert(v, i, item) do { \
    size_t xpir_idx_ = (i); \
    assert(xpir_idx_ <= (v)->len); \
    xpir_vec_reserve((v), (v)->len + 1); \
    memmove((v)->data + xpir_idx_ + 1, (v)->data + xpir_idx_, ((v)->len - xpir_idx_) * sizeof *(v)->data); \
    (v)->data[xpir_idx_] = (item); \
    (v)->len++; \
} while (0)

/// Removes the element at index `i`, shifting the following elements down.
/// Keeps the order. `i` must be < len (asserts).
#define xpir_vec_remove(v, i) do { \
    size_t xpir_idx_ = xpir_vec_check_((i), (v)->len); \
    memmove((v)->data + xpir_idx_, (v)->data + xpir_idx_ + 1, ((v)->len - xpir_idx_ - 1) * sizeof *(v)->data); \
    (v)->len--; \
} while (0)

/// Removes the element at index `i` by moving the last element into its place.
/// Fast, but does not keep the order. `i` must be < len (asserts).
#define xpir_vec_swap_remove(v, i) do { \
    size_t xpir_idx_ = xpir_vec_check_((i), (v)->len); \
    (v)->len--; \
    (v)->data[xpir_idx_] = (v)->data[(v)->len]; \
} while (0)

/// Appends `n` elements from the array `src`. May reallocate.
/// `src` must have the same element size as the vec (checked at compile time)
/// and must NOT point into the same vec.
#define xpir_vec_extend(v, src, n) do { \
    _Static_assert(sizeof *(src) == sizeof *(v)->data, "xpir_vec_extend: element size mismatch"); \
    size_t xpir_count_ = (n); \
    if (xpir_count_ > 0) { \
        xpir_vec_reserve((v), (v)->len + xpir_count_); \
        memcpy((v)->data + (v)->len, (src), xpir_count_ * sizeof *(v)->data); \
        (v)->len += xpir_count_; \
    } \
} while (0)

/// Shortens the vec to `n` elements. Does nothing if it is already shorter.
/// Keeps the allocated memory. Does not free what the elements own.
#define xpir_vec_truncate(v, n) do { \
    size_t xpir_new_len_ = (n); \
    if (xpir_new_len_ < (v)->len) { \
        (v)->len = xpir_new_len_; \
    } \
} while (0)

/// Creates an independent copy of a vec (shallow: elements are copied as
/// bytes, so don't use it if the elements own memory, like String).
/// The caller owns the result and must call xpir_vec_free.
#define xpir_vec_clone(v) ((__typeof__(*(v))){ xpir_vec_dup_((v)->data, (v)->len, sizeof *(v)->data), (v)->len, (v)->len })

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size);
void* xpir_vec_dup_(const void* src, size_t count, size_t elem_size);
static inline size_t xpir_vec_check_(size_t i, size_t len) {
    assert(i < len);
    (void)len;
    return i;
}

#ifdef XPIR_STRIP_PREFIXES
#define vec(T) xpir_vec(T)
#define vec_init() xpir_vec_init()
#define vec_from(VecType, ...) xpir_vec_from(VecType, __VA_ARGS__)
#define vec_reserve(v, n) xpir_vec_reserve(v, n)
#define vec_push(v, item) xpir_vec_push(v, item)
#define vec_pop(v) xpir_vec_pop(v)
#define vec_at(v, i) xpir_vec_at(v, i)
#define vec_is_empty(v) xpir_vec_is_empty(v)
#define vec_clear(v) xpir_vec_clear(v)
#define vec_foreach(it, v) xpir_vec_foreach(it, v)
#define vec_free(v) xpir_vec_free(v)
#define vec_free_each(v, fn) xpir_vec_free_each(v, fn)
#define vec_first(v) xpir_vec_first(v)
#define vec_last(v) xpir_vec_last(v)
#define vec_insert(v, i, item) xpir_vec_insert(v, i, item)
#define vec_remove(v, i) xpir_vec_remove(v, i)
#define vec_swap_remove(v, i) xpir_vec_swap_remove(v, i)
#define vec_extend(v, src, n) xpir_vec_extend(v, src, n)
#define vec_truncate(v, n) xpir_vec_truncate(v, n)
#define vec_clone(v) xpir_vec_clone(v)
#endif
