// CGameBlackboard's unit (1647): the copy assignment of a dictionary of keyed string-id tables (floats
// keyed by ids), keyed by string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CGameBlackboard.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;

template <class V>
struct UnkIdMap;

// Floats keyed by string ids, in UnkKeyedStrIds' layout.
struct UnkFloatsById_laeead8 {
    f32* values;
    CStrId* ids;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkFloatsById_laeead8(const UnkFloatsById_laeead8& other) {
        values = nullptr;
        ids = nullptr;
        count = 0;
        capacity = 0;
        step = other.step;
        flags = other.flags;
        allocator = other.allocator;
        fn_71000df22c(reinterpret_cast<UnkKeyedStrIds*>(this), other.count);
        __builtin_memcpy(values, other.values, (u64)other.count * sizeof(f32));
        count = other.count;
        count = other.count;
        for (u64 i = 0; i < count; ++i)
            new (&ids[i]) CStrId(other.ids[i]);
    }
    ~UnkFloatsById_laeead8() { fn_71000df388(reinterpret_cast<UnkKeyedStrIds*>(this)); }
};
static_assert(sizeof(UnkFloatsById_laeead8) == 0x28, "UnkFloatsById_laeead8 layout");

using UnkKeyedStrIdsDict_laeed64 = base::global::CRntSmallDictionary<CStrId, UnkKeyedStrIds>;
void fn_7100aeed64(UnkKeyedStrIdsDict_laeed64* self);

typedef base::global::CRntSmallDictionary<CStrId, UnkFloatsById_laeead8> UnkFloatsByIdDict_laeead8;

// Empties the dictionary, resizes it to the other's count, then copies the other's tables and keys.
UnkFloatsByIdDict_laeead8* fn_7100aeead8(UnkFloatsByIdDict_laeead8* self, const UnkFloatsByIdDict_laeead8* other) {
    if (self != other) {
        self->Clear();
        if (other->count != self->capacity) {
            fn_7100aeed64(reinterpret_cast<UnkKeyedStrIdsDict_laeed64*>(self));
            fn_7100aee918(reinterpret_cast<UnkIdMap<UnkKeyedStrIds>*>(self), other->count);
        }
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i)
            new (&self->values[i]) UnkFloatsById_laeead8(other->values[i]);
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i)
            new (&self->keys[i]) CStrId(other->keys[i]);
    }
    return self;
}
