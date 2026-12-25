// Unit 259 (the graphics system): adds a named vector under a new key; fails when the key is
// already in the table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkGfxNamedVectors;
void fn_71001d6c58(UnkGfxNamedVectors* self, u32 capacity);

// A string id that starts as the pool's empty string.
struct UnkEmptyStrId_l1d6e00 {
    base::global::StringPoolEntry* data;

    UnkEmptyStrId_l1d6e00() : data(nullptr) {
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
};

struct UnkNamedVector_l1d6e00 {
    UnkEmptyStrId_l1d6e00 name;
    UnkVector4D value;  // 0x8
};

struct UnkNamedVectors_l1d6e00 : base::global::CRntSmallDictionary<u64, UnkNamedVector_l1d6e00> {
    bool Contains(const u64& key) const { return Find(key) != End(); }

    // Appends an empty value under key and returns it.
    UnkNamedVector_l1d6e00& Add(const u64& key) {
        if (count == capacity)
            fn_71001d6c58(reinterpret_cast<UnkGfxNamedVectors*>(this), count + step);
        new (&keys[count]) u64(key);
        new (&values[count]) UnkNamedVector_l1d6e00();
        u32 n = ++count;
        return n ? *(&values[n] - 1) : *values;
    }
};

struct UnkGfxSystem_l1d6e00 {
    void** vtable;
    UnkNamedVectors_l1d6e00 named_vectors;  // 0x8
};

bool fn_71001d6e00(void* system, const u64* key, const CStrId* name, const f32* value) {
    UnkNamedVectors_l1d6e00& t = static_cast<UnkGfxSystem_l1d6e00*>(system)->named_vectors;
    if (t.Contains(*key))
        return false;
    UnkNamedVector_l1d6e00& entry = t.Add(*key);
    *reinterpret_cast<CStrId*>(&entry.name) = *name;
    base::math::Assign(entry.value, *reinterpret_cast<const CVector4D*>(value));
    return true;
}
