#pragma once

#include <stddef.h>
#include <assert.h>
#include <stdlib.h>

#define xpir_vec(T) struct { T* data; size_t len; size_t capacity; }

#define xpir_vec_init() { NULL, 0, 0 }

#define xpir_vec_reserve(v, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (v)->capacity) { \
        (v)->data = xpir_vec_grow_((v)->data, &(v)->capacity, xpir_want_, sizeof *(v)->data); \
    } \
} while (0)

#define xpir_vec_push(v, item) do { \
    xpir_vec_reserve((v), (v)->len + 1); \
    (v)->data[(v)->len] = (item); \
    (v)->len++; \
} while (0)

#define xpir_vec_pop(v) (assert((v)->len > 0), (v)->data[--(v)->len])

#define xpir_vec_foreach(it, v) for (__typeof__(*(v)->data)* it = (v)->data; it && it < (v)->data + (v)->len; it++)

#define xpir_vec_free(v) do { \
    free((v)->data); \
    (v)->data = NULL; \
    (v)->len = 0; \
    (v)->capacity = 0; \
} while (0)

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size);

#ifdef XPIR_STRIP_PREFIXES
#define vec(T) xpir_vec(T)
#define vec_init() xpir_vec_init()
#define vec_reserve(v, n) xpir_vec_reserve(v, n)
#define vec_push(v, item) xpir_vec_push(v, item)
#define vec_pop(v) xpir_vec_pop(v)
#define vec_foreach(it, v) xpir_vec_foreach(it, v)
#define vec_free(v) xpir_vec_free(v)
#endif