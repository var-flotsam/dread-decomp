// Unit 1102 (CXParasiteAIComponent hint): grows the table of colour bindings and their keys to hold
// `capacity` entries, moving the bindings over and destroying the old ones.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkColorBindings_e640c;

struct UnkBindingIds_l6ebca4 {
    u64 touch_id;
    u64 absorb_id;
};

// The effect path of a binding. The caller hands in the path pool, which a release may have replaced.
struct UnkBindingPath_l6ebca4 {
    StringPoolEntry* data;

    UnkBindingPath_l6ebca4(UnkBindingPath_l6ebca4& other, StringPool* pool) : data(other.data) {
        other.data = &pool->empty;
    }
    // Releases the path, leaving it empty. Returns the pool as it is afterwards.
    StringPool* Release(StringPool* pool) {
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
        return pool;
    }
};

// What one colour shows.
struct UnkBinding_l6ebca4 {
    UnkBindingIds_l6ebca4 ids;
    UnkBindingPath_l6ebca4 effect;  // 0x10
    CColor4F first;                 // 0x18
    CColor4F second;                // 0x28

    // Takes the other binding, leaving it the empty path.
    UnkBinding_l6ebca4(UnkBinding_l6ebca4& other, StringPool* pool)
        : ids(other.ids), effect(other.effect, pool), first(other.first), second(other.second) {}
    // Releases what the binding holds. Returns the path pool as it is afterwards.
    StringPool* Destroy(StringPool* pool) { return effect.Release(pool); }
};
static_assert(sizeof(UnkBinding_l6ebca4) == 0x38, "binding size");

using UnkBindingTable_l6ebca4 = base::global::CRntSmallDictionary<u32, UnkBinding_l6ebca4>;

// Moves the table's bindings from `old` to `dst`, emptying each old one.
static inline void MoveBindings(UnkBindingTable_l6ebca4* self, UnkBinding_l6ebca4* dst, UnkBinding_l6ebca4* old) {
    if (self->count == 0)
        return;
    StringPool* pool = g_file_path_pool;
    u32 i = 0;
    do {
        new (dst) UnkBinding_l6ebca4(*old, pool);
        pool = old->Destroy(pool);
        ++old;
        ++dst;
    } while (++i < self->count);
}

void fn_71006ebca4(UnkColorBindings_e640c* bindings, u32 capacity) {
    auto* self = reinterpret_cast<UnkBindingTable_l6ebca4*>(bindings);
    if (self->capacity >= capacity)
        return;
    UnkBinding_l6ebca4* values = static_cast<UnkBinding_l6ebca4*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkBinding_l6ebca4), 8, self->flags));
    u32* keys = static_cast<u32*>(self->allocator->Allocate((u64)capacity * sizeof(u32), 8, self->flags));
    if (UnkBinding_l6ebca4* old = self->values) {
        MoveBindings(self, values, old);
        self->allocator->Free(self->values);
    }
    if (self->keys) {
        memcpy(keys, self->keys, (u64)self->count * sizeof(u32));
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = keys;
    self->capacity = capacity;
}
