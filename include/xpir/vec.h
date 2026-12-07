#pragma once

#include <stddef.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "xpir/allocator.h"

// ---------- Vec ----------

/// Growable array of `T`. nullptr as `allocator` means malloc, so `= {}` is an empty vec.
/// Same `T` means same type (C23, e.g. GCC 15), no typedef needed. `T` must be a
/// single name: typedef `char*`, `unsigned int` or nested vecs first.
#define xpir_vec(T) struct xpir_vec_##T { T* data; size_t len; size_t capacity; const Allocator* allocator; }

/// Initializer for an empty vec using `allocator`, which must outlive the vec.
/// Outside a declaration, add a cast: v = (xpir_vec(int)) xpir_vec_init_in(&a);
#define xpir_vec_init_in(allocator) { nullptr, 0, 0, (allocator) }

#define XPIR_VEC_ELEM_(VecType) typeof(*((VecType*)0)->data)
#define XPIR_VEC_LEN_(VecType, ...) (sizeof((XPIR_VEC_ELEM_(VecType)[]){ __VA_ARGS__ }) / sizeof(XPIR_VEC_ELEM_(VecType)))

/// Creates a vec from one or more values. The caller must call xpir_vec_free.
///     xpir_vec(int) v = xpir_vec_from(xpir_vec(int), 1, 2, 3);
#define xpir_vec_from(VecType, ...) xpir_vec_from_in(VecType, nullptr, __VA_ARGS__)

/// Like xpir_vec_from, but memory comes from `allocator` (nullptr means malloc).
/// The `allocator` argument is evaluated twice.
#define xpir_vec_from_in(VecType, alloc_, ...) ((VecType){ \
    .data = xpir_vec_dup_((XPIR_VEC_ELEM_(VecType)[]){ __VA_ARGS__ }, XPIR_VEC_LEN_(VecType, __VA_ARGS__), sizeof(XPIR_VEC_ELEM_(VecType)), alignof(XPIR_VEC_ELEM_(VecType)), (alloc_)), \
    .len = XPIR_VEC_LEN_(VecType, __VA_ARGS__), \
    .capacity = XPIR_VEC_LEN_(VecType, __VA_ARGS__), \
    .allocator = (alloc_) })

/// Ensures room for at least `n` elements in total. May reallocate,
/// which invalidates all pointers into the vec.
#define xpir_vec_reserve(v, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (v)->capacity) { \
        (v)->data = xpir_vec_grow_((v)->data, &(v)->capacity, xpir_want_, sizeof *(v)->data, alignof(typeof(*(v)->data)), (v)->allocator); \
    } \
} while (0)

/// Appends `item` at the end, growing the vec if needed.
/// `item` must not refer to elements of the same vec.
#define xpir_vec_push(v, item) do { \
    xpir_vec_reserve((v), (v)->len + 1); \
    (v)->data[(v)->len] = (item); \
    (v)->len++; \
} while (0)

/// Removes the last element and returns it. Keeps the allocated memory.
/// The vec must not be empty (asserts).
#define xpir_vec_pop(v) (assert((v)->len > 0), (v)->data[--(v)->len])

/// Element at index `i`, which must be < `len` (asserts).
/// Can be assigned to: xpir_vec_at(&v, 2) = 5;
#define xpir_vec_at(v, i) ((v)->data[xpir_vec_check_((i), (v)->len)])

/// True if the vec has no elements.
/// Allocated capacity does not matter.
#define xpir_vec_is_empty(v) ((v)->len == 0)

/// Sets the length to 0 and keeps the allocated memory.
/// Does not free what the elements own.
#define xpir_vec_clear(v) ((v)->len = 0)

/// Loops over all elements, `it` points to the current one.
/// Don't add or remove elements inside the loop.
#define xpir_vec_foreach(it, v) for (typeof(*(v)->data)* it = (v)->data; it && it < (v)->data + (v)->len; it++)

/// Frees the memory and empties the vec. It keeps its allocator and can be reused.
/// Does not free what the elements own.
#define xpir_vec_free(v) ((void)(xpir_vec_release_((v)->data, (v)->capacity, sizeof *(v)->data, (v)->allocator), (v)->data = nullptr, (v)->len = 0, (v)->capacity = 0))

/// Like xpir_vec_foreach, then frees the vec. Don't `break` or `return` inside.
///     xpir_vec_free_each(s, &names) { xpir_string_free(s); }
#define xpir_vec_free_each(it, v) \
    for (int xpir_once_ = 1; xpir_once_; xpir_once_ = 0, xpir_vec_free(v)) \
        xpir_vec_foreach(it, v)

/// First element, can be assigned to.
/// The vec must not be empty (asserts).
#define xpir_vec_first(v) xpir_vec_at((v), 0)

/// Last element, can be assigned to.
/// The vec must not be empty (asserts).
#define xpir_vec_last(v) xpir_vec_at((v), (v)->len - 1)

/// Inserts `item` at index `i` (0..len, asserts) and shifts the rest up.
/// May reallocate. `item` must not refer to elements of the same vec.
#define xpir_vec_insert(v, i, item) do { \
    size_t xpir_idx_ = (i); \
    assert(xpir_idx_ <= (v)->len); \
    xpir_vec_reserve((v), (v)->len + 1); \
    memmove((v)->data + xpir_idx_ + 1, (v)->data + xpir_idx_, ((v)->len - xpir_idx_) * sizeof *(v)->data); \
    (v)->data[xpir_idx_] = (item); \
    (v)->len++; \
} while (0)

/// Removes the element at `i` and shifts the rest down, keeping the order.
/// `i` must be < `len` (asserts).
#define xpir_vec_remove(v, i) do { \
    size_t xpir_idx_ = xpir_vec_check_((i), (v)->len); \
    memmove((v)->data + xpir_idx_, (v)->data + xpir_idx_ + 1, ((v)->len - xpir_idx_ - 1) * sizeof *(v)->data); \
    (v)->len--; \
} while (0)

/// Removes the element at `i` by moving the last one into its place.
/// Fast, but changes the order. `i` must be < `len` (asserts).
#define xpir_vec_swap_remove(v, i) do { \
    size_t xpir_idx_ = xpir_vec_check_((i), (v)->len); \
    (v)->len--; \
    (v)->data[xpir_idx_] = (v)->data[(v)->len]; \
} while (0)

/// Appends `n` elements from `src`, which must not point into the same vec.
/// Element sizes must match (checked at compile time).
#define xpir_vec_extend(v, src, n) do { \
    static_assert(sizeof *(src) == sizeof *(v)->data, "xpir_vec_extend: element size mismatch"); \
    size_t xpir_count_ = (n); \
    if (xpir_count_ > 0) { \
        xpir_vec_reserve((v), (v)->len + xpir_count_); \
        memcpy((v)->data + (v)->len, (src), xpir_count_ * sizeof *(v)->data); \
        (v)->len += xpir_count_; \
    } \
} while (0)

/// Shortens the vec to `n` elements, if it is longer. Keeps the memory.
/// Does not free what the elements own.
#define xpir_vec_truncate(v, n) do { \
    size_t xpir_new_len_ = (n); \
    if (xpir_new_len_ < (v)->len) { \
        (v)->len = xpir_new_len_; \
    } \
} while (0)

/// Shallow copy using the same allocator. The caller must call xpir_vec_free.
/// Don't use it if the elements own memory, like String.
#define xpir_vec_clone(v) ((typeof(*(v))){ \
    .data = xpir_vec_dup_((v)->data, (v)->len, sizeof *(v)->data, alignof(typeof(*(v)->data)), (v)->allocator), \
    .len = (v)->len, \
    .capacity = (v)->len, \
    .allocator = (v)->allocator })

// ---------- Internal ----------

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size, size_t align, const Allocator* allocator);
void* xpir_vec_dup_(const void* src, size_t count, size_t elem_size, size_t align, const Allocator* allocator);
void xpir_vec_release_(void* data, size_t capacity, size_t elem_size, const Allocator* allocator);
static inline size_t xpir_vec_check_(size_t i, [[maybe_unused]] size_t len) {
    assert(i < len);
    return i;
}

#ifdef XPIR_STRIP_PREFIXES
#define vec(T) xpir_vec(T)
#define vec_init_in(allocator) xpir_vec_init_in(allocator)
#define vec_from(VecType, ...) xpir_vec_from(VecType, __VA_ARGS__)
#define vec_from_in(VecType, allocator, ...) xpir_vec_from_in(VecType, allocator, __VA_ARGS__)
#define vec_reserve(v, n) xpir_vec_reserve(v, n)
#define vec_push(v, item) xpir_vec_push(v, item)
#define vec_pop(v) xpir_vec_pop(v)
#define vec_at(v, i) xpir_vec_at(v, i)
#define vec_is_empty(v) xpir_vec_is_empty(v)
#define vec_clear(v) xpir_vec_clear(v)
#define vec_foreach(it, v) xpir_vec_foreach(it, v)
#define vec_free(v) xpir_vec_free(v)
#define vec_free_each(it, v) xpir_vec_free_each(it, v)
#define vec_first(v) xpir_vec_first(v)
#define vec_last(v) xpir_vec_last(v)
#define vec_insert(v, i, item) xpir_vec_insert(v, i, item)
#define vec_remove(v, i) xpir_vec_remove(v, i)
#define vec_swap_remove(v, i) xpir_vec_swap_remove(v, i)
#define vec_extend(v, src, n) xpir_vec_extend(v, src, n)
#define vec_truncate(v, n) xpir_vec_truncate(v, n)
#define vec_clone(v) xpir_vec_clone(v)
#endif
