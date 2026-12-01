#pragma once

#define XPIR_VEC(T) struct { T* data; size_t len; size_t capacity; }

#define XPIR_VEC_RESERVE(v, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (v)->capacity) { \
        size_t xpir_cap_ = (v)->capacity == 0 ? 4 : (v)->capacity * 2; \
        if (xpir_cap_ < xpir_want_) { \
            xpir_cap_ = xpir_want_; \
        } \
        if (xpir_cap_ > SIZE_MAX / sizeof *(v)->data) { \
            abort(); \
        } \
        (v)->data = realloc((v)->data, xpir_cap_ * sizeof *(v)->data); \
        if ((v)->data == NULL) { \
            abort(); \
        } \
        (v)->capacity = xpir_cap_; \
    } \
} while (0)

#ifdef XPIR_STRIP_PREFIXES
#define VEC(T) XPIR_VEC(T)
#define VEC_RESERVE(v, n) XPIR_VEC_RESERVE(v, n)
#endif

