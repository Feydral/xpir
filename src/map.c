#include <string.h>

#include "xpir/map.h"
#include "xpir/string.h"

static size_t mix(uint64_t x) {
    x += 0x9e3779b97f4a7c15u;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9u;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebu;
    return (size_t)(x ^ (x >> 31));
}

static size_t home_slot(const void* key, size_t (*hash)(const void*), size_t mask) {
    return mix(hash(key)) & mask;
}

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, size_t* slots, size_t slot_count, const Allocator* allocator) {
    const Allocator* a = xpir_allocator_or_std(allocator);
    a->free(a->ctx, entries, capacity * entry_size);
    a->free(a->ctx, slots, slot_count * sizeof *slots);
}

size_t xpir_hashmap_probe_(const void* entries, size_t entry_size, const size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*)) {
    size_t mask = slot_count - 1;
    size_t i = home_slot(key, hash, mask);

    while (slots[i] != 0) {
        const void* other = (const char*)entries + (slots[i] - 1) * entry_size;
        if (eq(other, key)) {
            break;
        }
        i = (i + 1) & mask;
    }
    return i;
}

void xpir_hashmap_index_(const void* entries, size_t entry_size, size_t len, size_t** slots, size_t* slot_count, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator) {
    size_t first = len - 1;
    if (len > *slot_count / 4 * 3) {
        const Allocator* a = xpir_allocator_or_std(allocator);
        size_t new_count = *slot_count == 0 ? 8 : *slot_count * 2;
        a->free(a->ctx, *slots, *slot_count * sizeof **slots);
        *slots = a->alloc(a->ctx, new_count * sizeof **slots, alignof(size_t));
        memset(*slots, 0, new_count * sizeof **slots);
        *slot_count = new_count;
        first = 0;
    }
    for (size_t i = first; i < len; i++) {
        const void* key = (const char*)entries + i * entry_size;
        size_t slot = xpir_hashmap_probe_(entries, entry_size, *slots, *slot_count, key, hash, eq);
        (*slots)[slot] = i + 1;
    }
}

void* xpir_hashmap_entry_(void* entries_ref, size_t* capacity, size_t entry_size, size_t entry_align, size_t value_offset, size_t key_size, size_t* len, size_t** slots, size_t* slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator, bool* inserted) {
    char* entries;
    memcpy(&entries, entries_ref, sizeof entries);

    size_t slot = 0;
    if (*slot_count != 0) {
        slot = xpir_hashmap_probe_(entries, entry_size, *slots, *slot_count, key, hash, eq);
        if ((*slots)[slot] != 0) {
            if (inserted != nullptr) {
                *inserted = false;
            }
            return entries + ((*slots)[slot] - 1) * entry_size + value_offset;
        }
    }

    if (*len == *capacity) {
        entries = xpir_vec_grow_(entries, capacity, *len + 1, entry_size, entry_align, allocator);
        memcpy(entries_ref, &entries, sizeof entries);
    }

    char* entry = entries + *len * entry_size;
    memcpy(entry, key, key_size);
    memset(entry + key_size, 0, entry_size - key_size);
    (*len)++;

    if (*len > *slot_count / 4 * 3) {
        xpir_hashmap_index_(entries, entry_size, *len, slots, slot_count, hash, eq, allocator);
    } else {
        (*slots)[slot] = *len;
    }
    if (inserted != nullptr) {
        *inserted = true;
    }
    return entry + value_offset;
}

bool xpir_hashmap_remove_(void* entries, size_t entry_size, size_t* len, size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), void* out) {
    if (slot_count == 0) {
        return false;
    }
    size_t mask = slot_count - 1;
    size_t hole = xpir_hashmap_probe_(entries, entry_size, slots, slot_count, key, hash, eq);
    if (slots[hole] == 0) {
        return false;
    }
    size_t index = slots[hole] - 1;

    if (out != nullptr) {
        memcpy(out, (char*)entries + index * entry_size, entry_size);
    }

    for (size_t i = (hole + 1) & mask; slots[i] != 0; i = (i + 1) & mask) {
        size_t home = home_slot((const char*)entries + (slots[i] - 1) * entry_size, hash, mask);
        if (((i - home) & mask) >= ((i - hole) & mask)) {
            slots[hole] = slots[i];
            hole = i;
        }
    }
    slots[hole] = 0;

    size_t last = --*len;
    if (index != last) {
        char* moved = (char*)entries + last * entry_size;
        slots[xpir_hashmap_probe_(entries, entry_size, slots, slot_count, moved, hash, eq)] = index + 1;
        memcpy((char*)entries + index * entry_size, moved, entry_size);
    }
    return true;
}

void* xpir_hashmap_get_(void* entries, size_t entry_size, size_t value_offset, const size_t* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*)) {
    if (slot_count == 0) {
        return nullptr;
    }
    size_t slot = slots[xpir_hashmap_probe_(entries, entry_size, slots, slot_count, key, hash, eq)];
    if (slot == 0) {
        return nullptr;
    }
    return (char*)entries + (slot - 1) * entry_size + value_offset;
}

void xpir_hashmap_clear_(size_t* slots, size_t slot_count) {
    if (slot_count != 0) {
        memset(slots, 0, slot_count * sizeof *slots);
    }
}

void xpir_hashmap_reindex_(const void* entries, size_t entry_size, size_t len, size_t* slots, size_t slot_count, size_t (*hash)(const void*), bool (*eq)(const void*, const void*)) {
    xpir_hashmap_clear_(slots, slot_count);
    for (size_t i = 0; i < len; i++) {
        const void* key = (const char*)entries + i * entry_size;
        slots[xpir_hashmap_probe_(entries, entry_size, slots, slot_count, key, hash, eq)] = i + 1;
    }
}

void xpir_hashmap_reserve_slots_(const void* entries, size_t entry_size, size_t len, size_t** slots, size_t* slot_count, size_t wanted, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator) {
    if (wanted <= *slot_count / 4 * 3) {
        return;
    }
    size_t new_count = *slot_count == 0 ? 8 : *slot_count;
    while (wanted > new_count / 4 * 3) {
        new_count *= 2;
    }

    const Allocator* a = xpir_allocator_or_std(allocator);
    a->free(a->ctx, *slots, *slot_count * sizeof **slots);
    *slots = a->alloc(a->ctx, new_count * sizeof **slots, alignof(size_t));
    memset(*slots, 0, new_count * sizeof **slots);
    *slot_count = new_count;

    for (size_t i = 0; i < len; i++) {
        const void* key = (const char*)entries + i * entry_size;
        (*slots)[xpir_hashmap_probe_(entries, entry_size, *slots, *slot_count, key, hash, eq)] = i + 1;
    }
}

size_t xpir_hash_str(const void* key) {
    const Str* str = key;
    uint64_t hash = 14695981039346656037u;
    for (size_t i = 0; i < str->len; i++) {
        hash ^= (unsigned char)str->ptr[i];
        hash *= 1099511628211u;
    }
    return (size_t)hash;
}

bool xpir_eq_str(const void* a, const void* b) {
    return xpir_str_eq(*(const Str*)a, *(const Str*)b);
}

size_t xpir_hash_string(const void* key) {
    Str str = xpir_str_from_string(key);
    return xpir_hash_str(&str);
}

bool xpir_eq_string(const void* a, const void* b) {
    return xpir_str_eq(xpir_str_from_string(a), xpir_str_from_string(b));
}

#define DEFINE_INT_KEY_FUNCTIONS(name, type) \
    size_t xpir_hash_##name(const void* key) { \
        type value; \
        memcpy(&value, key, sizeof value); \
        uint64_t wide = value; \
        return (size_t)(wide ^ (wide >> 32)); \
    } \
    bool xpir_eq_##name(const void* a, const void* b) { \
        return memcmp(a, b, sizeof(type)) == 0; \
    }

DEFINE_INT_KEY_FUNCTIONS(u8, uint8_t)
DEFINE_INT_KEY_FUNCTIONS(u16, uint16_t)
DEFINE_INT_KEY_FUNCTIONS(u32, uint32_t)
DEFINE_INT_KEY_FUNCTIONS(u64, uint64_t)
