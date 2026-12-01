#pragma once

#define XPIR_VEC(T) struct { T* data; size_t len; size_t capacity; }

#ifdef XPIR_STRIP_PREFIXES
#define VEC(T) XPIR_VEC(T)
#endif