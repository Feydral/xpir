#pragma once

#include <stddef.h>
#include <stdint.h>

#include "xpir/vec.h"
#include "xpir/allocator.h"

/// One slot of the index. `index` is the entry position plus one (0 means empty),
/// `hash` the scrambled hash of its key.
typedef struct {
    uint32_t index;
    uint32_t hash;
} XpirHashSlot;

/// Hash map from `K` to `V`. Create it with xpir_hashmap_init or xpir_hashmap_init_in.
/// `K` and `V` must each be a single name, like `T` in xpir_vec.
#define xpir_hashmap(K, V) struct xpir_hashmap_##K##_##V { \
    struct xpir_hashmap_entry_##K##_##V { K key; V value; }* entries; \
    size_t len; \
    size_t capacity; \
    XpirHashSlot* slots; \
    size_t slot_count; \
    const Allocator* allocator; \
    size_t (*hash)(const void* key); \
    bool (*eq)(const void* a, const void* b); \
}

/// Initializer for an empty map using malloc. `hash` and `eq` work on pointers to keys.
#define xpir_hashmap_init(hash, eq) xpir_hashmap_init_in((hash), (eq), nullptr)

/// Initializer for an empty map using malloc. `hash` and `eq` work on pointers to keys.
/// `hash` may be simple, the map scrambles the result itself.
#define xpir_hashmap_init_in(hash, eq, allocator) { nullptr, 0, 0, nullptr, 0, (allocator), (hash), (eq) }

/// Frees the memory and empties the map. It keeps its allocator and can be reused.
/// Does not free what the keys and values own.
#define xpir_hashmap_free(m) ((void)( \
    xpir_hashmap_release_((m)->entries, (m)->capacity, sizeof *(m)->entries, (m)->slots, (m)->slot_count, (m)->allocator), \
    (m)->entries = nullptr, (m)->len = 0, (m)->capacity = 0, \
    (m)->slots = nullptr, (m)->slot_count = 0))

/// Like xpir_hashmap_foreach, then frees the map. Don't `break` or `return` inside.
///     xpir_hashmap_free_each(e, &names) { xpir_string_free(&e->key); }
#define xpir_hashmap_free_each(it, m) \
    for (int xpir_once_ = 1; xpir_once_; xpir_once_ = 0, xpir_hashmap_free(m)) \
        xpir_hashmap_foreach(it, m)

/// Inserts the pair, or replaces the value if the key exists (the old key is kept).
#define xpir_hashmap_insert(m, key_, value_) do { \
    typeof((m)->entries->value) xpir_value_ = (value_); \
    *xpir_hashmap_entry(m, key_, nullptr) = xpir_value_; \
} while (0)

/// Inserts the pair only if the key is missing. Returns true if it was inserted.
/// Otherwise the map stays unchanged, and the caller still owns `value_` and `key_`.
///     if (!xpir_hashmap_try_insert(&names, id, name)) { xpir_string_free(&name); }
#define xpir_hashmap_try_insert(m, key_, value_) xpir_hashmap_try_insert_( \
    &(m)->entries, &(m)->capacity, sizeof *(m)->entries, alignof(typeof(*(m)->entries)), \
    offsetof(typeof(*(m)->entries), value), sizeof (m)->entries->key, \
    &(m)->len, &(m)->slots, &(m)->slot_count, &((typeof((m)->entries->key)[]){ (key_) })[0], \
    (m)->hash, (m)->eq, (m)->allocator, \
    &(typeof((m)->entries->value)){ (value_) }, sizeof (m)->entries->value)

/// Removes the key. Returns false if it was not there. Moves the last entry into the gap.
#define xpir_hashmap_remove(m, key_) xpir_hashmap_remove_( \
    (m)->entries, sizeof *(m)->entries, &(m)->len, (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq, nullptr)

/// Removes the key and keeps the order of the other entries. Returns false if it was not there.
/// Slower than xpir_hashmap_remove: it takes time proportional to the size of the map.
#define xpir_hashmap_shift_remove(m, key_) xpir_hashmap_shift_remove_( \
    (m)->entries, sizeof *(m)->entries, &(m)->len, (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq)

/// Inserts the pair, or replaces the value if the key exists (the old key is kept).
/// Returns true if the key existed. Then the old value is copied to `*old` unless it is nullptr.
///     String previous;
///     if (xpir_hashmap_replace(&names, id, name, &previous)) { xpir_string_free(&previous); }
#define xpir_hashmap_replace(m, key_, value_, old) xpir_hashmap_replace_( \
    &(m)->entries, &(m)->capacity, sizeof *(m)->entries, alignof(typeof(*(m)->entries)), \
    offsetof(typeof(*(m)->entries), value), sizeof (m)->entries->key, \
    &(m)->len, &(m)->slots, &(m)->slot_count, &((typeof((m)->entries->key)[]){ (key_) })[0], \
    (m)->hash, (m)->eq, (m)->allocator, \
    &(typeof((m)->entries->value)){ (value_) }, sizeof (m)->entries->value, \
    (typeof(&(m)->entries->value)){ (old) })

/// Like xpir_hashmap_remove, but copies the removed entry (key and value) to `*out`.
///     typeof(*names.entries) e;
///     if (xpir_hashmap_take(&names, id, &e)) { xpir_string_free(&e.value); }
#define xpir_hashmap_take(m, key_, out) xpir_hashmap_remove_( \
    (m)->entries, sizeof *(m)->entries, &(m)->len, (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq, (typeof((m)->entries)){ (out) })

/// Returns a pointer to the value of `key_`, or nullptr if it is not there.
#define xpir_hashmap_get(m, key_) ((typeof(&(m)->entries->value)) xpir_hashmap_get_( \
    (m)->entries, sizeof *(m)->entries, offsetof(typeof(*(m)->entries), value), (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq))

/// The value of `key_`, or `fallback` if it is not there.
#define xpir_hashmap_get_or(m, key_, fallback) (*(typeof(&(m)->entries->value)) xpir_hashmap_or_( xpir_hashmap_get(m, key_), &(typeof((m)->entries->value)){ (fallback) }))

/// Pointer to the value of `key_`. Inserts it with a zeroed value if missing.
/// Sets `*inserted` unless it is nullptr. The pointer is invalid after the next insert.
#define xpir_hashmap_entry(m, key_, inserted) ((typeof(&(m)->entries->value)) xpir_hashmap_entry_( \
    &(m)->entries, &(m)->capacity, sizeof *(m)->entries, alignof(typeof(*(m)->entries)), \
    offsetof(typeof(*(m)->entries), value), sizeof (m)->entries->key, \
    &(m)->len, &(m)->slots, &(m)->slot_count, &((typeof((m)->entries->key)[]){ (key_) })[0], \
    (m)->hash, (m)->eq, (m)->allocator, (inserted)))

/// Returns a pointer to the whole entry of `key_`, or nullptr if it is not there.
/// Don't change `key` through it. The pointer is invalid after the next insert or remove.
///     auto e = xpir_hashmap_get_entry(&names, id);
#define xpir_hashmap_get_entry(m, key_) ((typeof((m)->entries)) xpir_hashmap_get_( \
    (m)->entries, sizeof *(m)->entries, 0, (m)->slots, (m)->slot_count, \
    &((typeof((m)->entries->key)[]){ (key_) })[0], (m)->hash, (m)->eq))

/// Loops over all entries, `it` points to the current one (`it->key`, `it->value`).
/// Don't add or remove entries inside the loop.
#define xpir_hashmap_foreach(it, m) for (typeof(*(m)->entries)* it = (m)->entries; it && it < (m)->entries + (m)->len; it++)

/// Returns true if `key_` is in the map.
#define xpir_hashmap_contains(m, key_) (xpir_hashmap_get(m, key_) != nullptr)

/// Returns true if the map has no entries.
#define xpir_hashmap_is_empty(m) ((m)->len == 0)

/// Removes all entries but keeps the memory. Does not free what the keys and values own.
#define xpir_hashmap_clear(m) ((void)(xpir_hashmap_clear_((m)->slots, (m)->slot_count), (m)->len = 0))

/// Keeps only the entries for which `keep` is true, `it` points to the current entry.
/// The order of the kept entries stays the same. Does not free what removed keys and values own.
///     xpir_hashmap_retain(&counts, e, e->value > 1);
#define xpir_hashmap_retain(m, it, keep) xpir_hashmap_drain_if(it, m, !(keep)) {}

/// Removes every entry for which `remove_` is true and runs the block once for each removed
/// entry, so it can free what the key and value own. `it` points to the current entry.
/// The order of the kept entries stays the same. Don't `return` or `goto` out of the block.
///     xpir_hashmap_drain_if(e, &prices, e->value < 0.6) { xpir_string_free(&e->key); }
#define xpir_hashmap_drain_if(it, m, remove) \
    for (size_t xpir_old_ = (m)->len, xpir_kept_ = 0, xpir_i_ = 0; \
         xpir_i_ < xpir_old_ || ((m)->len = xpir_kept_, \
             xpir_kept_ != xpir_old_ \
                 ? xpir_hashmap_reindex_((m)->entries, sizeof *(m)->entries, (m)->len, (m)->slots, (m)->slot_count, (m)->hash, (m)->eq) \
                 : (void)0, \
             false); \
         xpir_i_++) \
        for (typeof(*(m)->entries)* it = (m)->entries + xpir_i_; \
             it != nullptr && ((remove) || ((m)->entries[xpir_kept_++] = *it, false)); \
             it = nullptr)

/// The value of `key_`, which must be in the map (asserts).
#define xpir_hashmap_at(m, key_) (*(typeof(&(m)->entries->value)) xpir_hashmap_check_(xpir_hashmap_get(m, key_)))

/// Ensures room for at least `n` entries in total without rehashing. May reallocate,
/// which invalidates all pointers into the map.
#define xpir_hashmap_reserve(m, n) do { \
    size_t xpir_want_ = (n); \
    if (xpir_want_ > (m)->capacity) { \
        (m)->entries = xpir_vec_grow_((m)->entries, &(m)->capacity, xpir_want_, sizeof *(m)->entries, alignof(typeof(*(m)->entries)), (m)->allocator); \
    } \
    xpir_hashmap_reserve_slots_((m)->entries, sizeof *(m)->entries, (m)->len, &(m)->slots, &(m)->slot_count, xpir_want_, (m)->hash, (m)->eq, (m)->allocator); \
} while (0)

/// Shallow copy using the same allocator. The caller must call xpir_hashmap_free.
/// Don't use it if the keys or values own memory, like String.
#define xpir_hashmap_clone(m) ((typeof(*(m))){ \
    .entries = xpir_vec_dup_((m)->entries, (m)->len, sizeof *(m)->entries, alignof(typeof(*(m)->entries)), (m)->allocator), \
    .len = (m)->len, \
    .capacity = (m)->len, \
    .slots = xpir_vec_dup_((m)->slots, (m)->slot_count, sizeof *(m)->slots, alignof(XpirHashSlot), (m)->allocator), \
    .slot_count = (m)->slot_count, \
    .allocator = (m)->allocator, \
    .hash = (m)->hash, \
    .eq = (m)->eq })

void xpir_hashmap_release_(void* entries, size_t capacity, size_t entry_size, XpirHashSlot* slots, size_t slot_count, const Allocator* allocator);
size_t xpir_hashmap_probe_(const void* entries, size_t entry_size, const XpirHashSlot* slots, size_t slot_count, const void* key, uint32_t key_hash, bool (*eq)(const void*, const void*));
void xpir_hashmap_index_(const void* entries, size_t entry_size, size_t len, XpirHashSlot** slots, size_t* slot_count, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator);
bool xpir_hashmap_remove_(void* entries, size_t entry_size, size_t* len, XpirHashSlot* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), void* out);
bool xpir_hashmap_shift_remove_(void* entries, size_t entry_size, size_t* len, XpirHashSlot* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*));
bool xpir_hashmap_replace_(void* entries_ref, size_t* capacity, size_t entry_size, size_t entry_align, size_t value_offset, size_t key_size, size_t* len, XpirHashSlot** slots, size_t* slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator, const void* value, size_t value_size, void* old);
void* xpir_hashmap_get_(void* entries, size_t entry_size, size_t value_offset, const XpirHashSlot* slots, size_t slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*));
void xpir_hashmap_clear_(XpirHashSlot* slots, size_t slot_count);
void xpir_hashmap_reindex_(const void* entries, size_t entry_size, size_t len, XpirHashSlot* slots, size_t slot_count, size_t (*hash)(const void*), bool (*eq)(const void*, const void*));
void* xpir_hashmap_entry_(void* entries_ref, size_t* capacity, size_t entry_size, size_t entry_align, size_t value_offset, size_t key_size, size_t* len, XpirHashSlot** slots, size_t* slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator, bool* inserted);
void xpir_hashmap_reserve_slots_(const void* entries, size_t entry_size, size_t len, XpirHashSlot** slots, size_t* slot_count, size_t wanted, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator);
bool xpir_hashmap_try_insert_(void* entries_ref, size_t* capacity, size_t entry_size, size_t entry_align, size_t value_offset, size_t key_size, size_t* len, XpirHashSlot** slots, size_t* slot_count, const void* key, size_t (*hash)(const void*), bool (*eq)(const void*, const void*), const Allocator* allocator, const void* value, size_t value_size);
static inline void* xpir_hashmap_check_(void* value) {
    assert(value != nullptr);
    return value;
}
static inline void* xpir_hashmap_or_(void* value, void* fallback) {
    return value != nullptr ? value : fallback;
}

/// Ready-made `hash` and `eq` for xpir_hashmap_init, they take pointers to keys.
/// Does not copy the keys, so the bytes must outlive the map.
///     xpir_hashmap(Str, int) m = xpir_hashmap_init(xpir_hash_str, xpir_eq_str);
size_t xpir_hash_str(const void* key);
bool xpir_eq_str(const void* a, const void* b);

/// Like xpir_hash_str and xpir_eq_str, but for String keys.
/// Does not free the keys, use xpir_hashmap_free_each for that.
size_t xpir_hash_string(const void* key);
bool xpir_eq_string(const void* a, const void* b);

/// Ready-made `hash` and `eq` for integer keys, named by their size in bits: u8, u16, u32 and u64.
/// The sign does not matter, so xpir_hash_u32 also fits int, int32_t, enums and so on.
/// Pointers, size_t and uintptr_t fit u64 on 64-bit platforms.
///     xpir_hashmap(int, Str) m = xpir_hashmap_init(xpir_hash_u32, xpir_eq_u32);
size_t xpir_hash_u8(const void* key);
bool xpir_eq_u8(const void* a, const void* b);
size_t xpir_hash_u16(const void* key);
bool xpir_eq_u16(const void* a, const void* b);
size_t xpir_hash_u32(const void* key);
bool xpir_eq_u32(const void* a, const void* b);
size_t xpir_hash_u64(const void* key);
bool xpir_eq_u64(const void* a, const void* b);

#ifdef XPIR_STRIP_PREFIXES
#define hashmap(K, V) xpir_hashmap(K, V)
#define hashmap_init(hash, eq) xpir_hashmap_init(hash, eq)
#define hashmap_init_in(hash, eq, allocator) xpir_hashmap_init_in(hash, eq, allocator)
#define hashmap_free(m) xpir_hashmap_free(m)
#define hashmap_free_each(it, m) xpir_hashmap_free_each(it, m)
#define hashmap_insert(m, key, value) xpir_hashmap_insert(m, key, value)
#define hashmap_try_insert(m, key, value) xpir_hashmap_try_insert(m, key, value)
#define hashmap_remove(m, key) xpir_hashmap_remove(m, key)
#define hashmap_shift_remove(m, key) xpir_hashmap_shift_remove(m, key)
#define hashmap_replace(m, key, value, old) xpir_hashmap_replace(m, key, value, old)
#define hashmap_take(m, key, out) xpir_hashmap_take(m, key, out)
#define hashmap_get(m, key) xpir_hashmap_get(m, key)
#define hashmap_get_or(m, key, fallback) xpir_hashmap_get_or(m, key, fallback)
#define hashmap_entry(m, key, inserted) xpir_hashmap_entry(m, key, inserted)
#define hashmap_get_entry(m, key) xpir_hashmap_get_entry(m, key)
#define hashmap_foreach(it, m) xpir_hashmap_foreach(it, m)
#define hashmap_contains(m, key) xpir_hashmap_contains(m, key)
#define hashmap_is_empty(m) xpir_hashmap_is_empty(m)
#define hashmap_clear(m) xpir_hashmap_clear(m)
#define hashmap_retain(m, it, keep) xpir_hashmap_retain(m, it, keep)
#define hashmap_drain_if(it, m, remove) xpir_hashmap_drain_if(it, m, remove)
#define hashmap_at(m, key) xpir_hashmap_at(m, key)
#define hashmap_reserve(m, n) xpir_hashmap_reserve(m, n)
#define hashmap_clone(m) xpir_hashmap_clone(m)

#define hash_str xpir_hash_str
#define eq_str xpir_eq_str
#define hash_string xpir_hash_string
#define eq_string xpir_eq_string
#define hash_u8 xpir_hash_u8
#define eq_u8 xpir_eq_u8
#define hash_u16 xpir_hash_u16
#define eq_u16 xpir_eq_u16
#define hash_u32 xpir_hash_u32
#define eq_u32 xpir_eq_u32
#define hash_u64 xpir_hash_u64
#define eq_u64 xpir_eq_u64
#endif
