#pragma once

// The engine's small dictionary, base::global::CRntSmallDictionary (the name reflection gives it): the values
// and the keys in two parallel arrays of the same capacity, searched in order. The copies, the insertion, the
// erase and the destructor are not written here: the reflection descriptors have them by address, and
// destroying one of these frees nothing (the original's destructor frees both arrays, 0x71000d7ef8).
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CRntVector.h"
#include "types.h"

namespace base::global {

template <class K, class V>
struct CRntSmallDictionary {
    using key_type = K;
    using value_type = V;

    V* values = nullptr;
    K* keys = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;  // capacity grows by this many entries
    u32 flags;      // passed to the allocator
    IAllocator* allocator = GetDefaultAllocator();

    explicit CRntSmallDictionary(u32 flags) : flags(flags) {}

    // Takes over other's arrays, leaving it empty.
    CRntSmallDictionary(CRntSmallDictionary&& other)
        : values(other.values), keys(other.keys), count(other.count), capacity(other.capacity),
          step(other.step), flags(other.flags), allocator(other.allocator) {
        other.count = 0;
        other.values = nullptr;
        other.keys = nullptr;
    }

    // The number of entries, widened (a property's getter and setter are the last functions registered:
    // base/reflection/ReflectedFields.h counts back from it).
    u64 size() const { return count; }

    V* End() { return &values[count]; }
    const V* End() const { return &values[count]; }

    // The value under key, or End().
    V* Find(const K& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    const V* Find(const K& key) const {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }

    // The value whose key `equal` accepts, or End(): the find for keys the original compares through
    // a function rather than == (fn_71001389ac, CRntString keys compared by fn_710007f120).
    template <class Equal>
    V* FindIf(Equal equal) {
        for (u32 i = 0; i < count; ++i)
            if (equal(keys[i]))
                return &values[i];
        return End();
    }

    // Reallocates both arrays to new_capacity entries, copying the entries over bitwise (for keys and values
    // that are plain words) and freeing the old arrays. The original's reserves test the capacity
    // (fn_7100018244, fn_71001d7e18); where one is inlined after `count == capacity` the compiled test reads
    // the count (fn_7100dd0b9c), so this tests the count.
    void Grow(u32 new_capacity) {
        if (count >= new_capacity)
            return;
        V* new_values = static_cast<V*>(allocator->Allocate((u64)new_capacity * sizeof(V), 8, flags));
        K* new_keys = static_cast<K*>(allocator->Allocate((u64)new_capacity * sizeof(K), 8, flags));
        if (values) {
            __builtin_memcpy(new_values, values, (u64)count * sizeof(V));
            allocator->Free(values);
        }
        if (keys) {
            __builtin_memcpy(new_keys, keys, (u64)count * sizeof(K));
            allocator->Free(keys);
        }
        values = new_values;
        keys = new_keys;
        capacity = new_capacity;
    }

    // Destroys the keys, then the values, keeping the arrays.
    void Clear() {
        if (keys) {
            for (u64 i = 0; i < count; ++i)
                keys[i].~K();
        }
        if (values) {
            for (u64 i = 0; i < count; ++i)
                values[i].~V();
        }
        count = 0;
    }

    // Takes over other's arrays, leaving it empty; the arrays it held are not freed. The fields are taken
    // in the original's order.
    CRntSmallDictionary& operator=(CRntSmallDictionary&& other) {
        if (this != &other) {
            Clear();
            allocator = other.allocator;
            keys = other.keys;
            values = other.values;
            capacity = other.capacity;
            count = other.count;
            flags = other.flags;
            step = other.step;
            other.count = 0;
            other.values = nullptr;
            other.keys = nullptr;
        }
        return *this;
    }

    // Equal when the counts are and every key of this one is in other with an equal value.
    bool operator==(const CRntSmallDictionary& other) const {
        if (count != other.count)
            return false;
        for (u32 i = 0; i < count; ++i) {
            const V* v = other.Find(keys[i]);
            if (v == other.End() || !(*v == values[i]))
                return false;
        }
        return true;
    }
};
static_assert(sizeof(CRntSmallDictionary<u64, u64>) == 0x28, "CRntSmallDictionary layout");

}  // namespace base::global
