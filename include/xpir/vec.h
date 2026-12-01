#pragma once

#include <stddef.h>

#define XPIR_VEC(T) struct { T* data; size_t len; size_t capacity; }

#define XPIR_VEC_INIT() { NULL, 0, 0 }

#define XPIR_VEC_RESERVE(v, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (v)->capacity) { \
        (v)->data = xpir_vec_grow_((v)->data, &(v)->capacity, xpir_want_, sizeof *(v)->data); \
    } \
} while (0)

#define XPIR_VEC_PUSH(v, item) do { \
    XPIR_VEC_RESERVE((v), (v)->len + 1); \
    (v)->data[(v)->len] = (item); \
    (v)->len++; \
} while (0)

#define XPIR_VEC_FOREACH(it, v) for (__typeof__(*(v)->data)* it = (v)->data; it && it < (v)->data + (v)->len; it++)

void* xpir_vec_grow_(void* data, size_t* capacity, size_t wanted, size_t elem_size);

#ifdef XPIR_STRIP_PREFIXES
#define VEC(T) XPIR_VEC(T)
#define VEC_INIT() XPIR_VEC_INIT()
#define VEC_RESERVE(v, n) XPIR_VEC_RESERVE(v, n)
#define VEC_PUSH(v, item) XPIR_VEC_PUSH(v, item)
#define VEC_FOREACH(it, v) XPIR_VEC_FOREACH(it, v)
#endif

