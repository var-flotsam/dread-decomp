// Copies of fn_7100d40474 (src/game/logic/collision/CCollider/fn_7100d3d424.cpp), which the binary
// repeats at other addresses: fn_7100241948.
// Resets and assignments of small holders of string ids: a two-state variant (state 1 holds a
// string id and a reference; state 2 holds nothing to destroy) reset to state 0, a counted
// array of ids stored after its count, and a move-assignment of an id with two values that
// destroys the old id first.
#include <new>

#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkClearedArray.h"
#include "game/UnkIdPairCopy.h"
#include "game/UnkRecord118.h"
#include "game/UnkReleasedStrIdRecords.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2566.h"
#include "game/UnkUnionRefObject.h"
#include "game/UnkUnionRefPtr.h"
#include "types.h"

using namespace base::global;

struct UnkRefObject_241948 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkRefPtr_241948 {
    UnkRefObject_241948* ptr;

    ~UnkRefPtr_241948() {
        if (UnkRefObject_241948* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkIdRef_241948 {
    UnkReleasedStrId id;
    UnkRefPtr_241948 ref;
};

struct UnkIdRefVariant_241948 {
    union {
        UnkIdRef_241948 id_ref;
    };
    s32 state;

    void Reset() {
        switch (state) {
        case 1:
            id_ref.~UnkIdRef_241948();
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }
};

struct UnkVariantHolder_241948 {
    u64 field_0x0;
    UnkIdRefVariant_241948 variant;
};

// Copy-assignment of a polymorphic record: a value, a string id and 0x1c plain bytes (copied as
// one block).
struct UnkIdBlockRecord_241948 {
    void* vtable;
    u32 field_0x8;
    CStrId id;
    u8 data[0x1c];

    UnkIdBlockRecord_241948& operator=(const UnkIdBlockRecord_241948& other) {
        if (this != &other) {
            field_0x8 = other.field_0x8;
            id = other.id;
            __builtin_memcpy(data, other.data, sizeof(data));
        }
        return *this;
    }
};

// Releases the old id, then takes the other's (leaving it empty).
__attribute__((always_inline)) static inline void MoveAssign(UnkReleasedStrId* self, UnkReleasedStrId* other) {
    self->~UnkReleasedStrId();
    self->data = other->data;
    other->data = &g_string_pool->empty;
}

UnkMovedArray<UnkUnionRefPtr>* fn_7100241948(UnkMovedArray<UnkUnionRefPtr>* self, UnkMovedArray<UnkUnionRefPtr>* other) {
    if (self != other)
        self->MoveFrom<u32>(other);
    return self;
}

UnkMovedArray<UnkFreedVector<u32>>* fn_7100d43c6c(UnkMovedArray<UnkFreedVector<u32>>* self,
                                                   UnkMovedArray<UnkFreedVector<u32>>* other);

UnkMovedArray<UnkFreedVectorPair>* fn_7100e52a58(UnkMovedArray<UnkFreedVectorPair>* self,
                                                  UnkMovedArray<UnkFreedVectorPair>* other);

template <class T, class Index>
static inline UnkSecondPtrArray<T>* MoveAssign(UnkSecondPtrArray<T>* self, UnkSecondPtrArray<T>* other) {
    if (self != other) {
        if (self->data)
            for (Index i = 0; i < self->count; ++i)
                self->data[i].~T();
        self->count = 0;
        self->allocator = other->allocator;
        self->field_0x8 = other->field_0x8;
        self->data = other->data;
        self->capacity = other->capacity;
        self->count = other->count;
        self->field_0x1c = other->field_0x1c;
        self->field_0x18 = other->field_0x18;
        other->count = 0;
        other->data = nullptr;
        other->field_0x8 = nullptr;
    }
    return self;
}

UnkSecondPtrArray<UnkFreedVectorPair>* fn_7100e54838(UnkSecondPtrArray<UnkFreedVectorPair>* self,
                                                      UnkSecondPtrArray<UnkFreedVectorPair>* other);

// Copy-assignment of an array of array pairs through its out-of-line Reserve (fn_7100e52b58) and
// PushBack.

// Copy-assignments of maps of ids to values (values at 0, keys at 8, sharing one count): both
// sides are destroyed, the storage is reallocated when the other's count differs from the
// capacity, then the values are assigned and the keys copied, counting a use of each.
template <class V>
using UnkIdMap = base::global::CRntSmallDictionary<UnkReleasedStrId, V>;

// Grows both arrays, moving the values (destroying the old ones with Destroy) and the keys.
template <class V, void (*Destroy)(V*)>
static inline void Reserve(UnkIdMap<V>* self, u32 capacity) {
    if (self->capacity < capacity) {
        V* values = static_cast<V*>(self->allocator->Allocate((u64)capacity * sizeof(V), 8, self->flags));
        auto* keys = static_cast<UnkReleasedStrId*>(
            self->allocator->Allocate((u64)capacity * sizeof(UnkReleasedStrId), 8, self->flags));
        if (V* src = self->values) {
            V* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
                new (dst) V(static_cast<V&&>(*src));
                Destroy(src);
            }
            self->allocator->Free(self->values);
        }
        if (UnkReleasedStrId* src = self->keys) {
            UnkReleasedStrId* dst = keys;
            for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
                new (dst) UnkReleasedStrId(static_cast<UnkReleasedStrId&&>(*src));
                src->~UnkReleasedStrId();
            }
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = capacity;
    }
}

// Shrinks both arrays to the count, moving the values (destroying the old ones with Destroy) and
// copying the keys (counting a use) before releasing the old ones.
template <class V, void (*Destroy)(V*)>
static inline void ShrinkToFit(UnkIdMap<V>* self) {
    if (self->count == self->capacity)
        return;
    V* values = static_cast<V*>(self->allocator->Allocate((u64)self->count * sizeof(V), 8, self->flags));
    auto* keys = static_cast<UnkReleasedStrId*>(
        self->allocator->Allocate((u64)self->count * sizeof(UnkReleasedStrId), 8, self->flags));
    if (V* src = self->values) {
        V* dst = values;
        for (u32 i = 0; i < self->count; ++i, ++src, ++dst) {
            new (dst) V(static_cast<V&&>(*src));
            Destroy(src);
        }
        self->allocator->Free(self->values);
    }
    if (UnkReleasedStrId* src = self->keys) {
        for (u32 i = 0; i < self->count; ++i, ++src) {
            StringPoolEntry* data = src->data;
            __builtin_memcpy(&keys[i], &data, sizeof(data));
            if (&g_string_pool->empty != data)
                ++data->ref_count;
            src->~UnkReleasedStrId();
        }
        self->allocator->Free(self->keys);
    }
    self->values = values;
    self->keys = keys;
    self->capacity = self->count;
}

template <class V, void (*Destroy)(V*), void (*Free)(UnkIdMap<V>*), void (*Allocate)(UnkIdMap<V>*, u32),
          V* (*AssignValue)(V*, const V*)>
static inline UnkIdMap<V>* Assign(UnkIdMap<V>* self, const UnkIdMap<V>* other) {
    if (self != other) {
        if (self->keys)
            for (u64 i = 0; i < self->count; ++i)
                self->keys[i].~UnkReleasedStrId();
        if (self->values)
            for (u32 i = 0; i < self->count; ++i)
                Destroy(&self->values[i]);
        self->count = 0;
        if (other->count != self->capacity) {
            Free(self);
            Allocate(self, other->count);
        }
        self->count = other->count;
        for (u32 i = 0; i < self->count; ++i)
            AssignValue(&self->values[i], &other->values[i]);
        self->count = other->count;
        for (u32 i = 0; i < self->count; ++i) {
            StringPoolEntry* data = other->keys[i].data;
            self->keys[i] = data;
            if (&g_string_pool->empty != data)
                ++data->ref_count;
        }
    }
    return self;
}

// Ids to arrays of array pairs.
using UnkPairArrayValue = UnkSecondPtrArray<UnkFreedVectorPair>;
using UnkIdPairArrayMap = UnkIdMap<UnkPairArrayValue>;

__attribute__((noinline)) void fn_7100e5854c(UnkIdPairArrayMap* self, u32 capacity);
__attribute__((noinline)) void fn_7100e588d0(UnkIdPairArrayMap* self);

// NON_MATCHING(minor): in the key loop the original steps the old key with its own pointer;
// ours addresses it from the shared index.
void fn_7100e588d0(UnkIdPairArrayMap* self);

void fn_7100e5854c(UnkIdPairArrayMap* self, u32 capacity);

// Ids to 0x60-byte records: plain words, two string ids and an array of string ids (destroyed by
// fn_7100e4a1d0 and copied by fn_7100e4fd1c, both in fn_7100e4fd1c.cpp).
struct UnkRecord60_241948 {
    u32 field_0x0[10];
    StringPoolEntry* id_0x28;
    StringPoolEntry* id_0x30;
    StringPoolEntry** ids;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x4c;
    u32 flags;
    base::IAllocator* allocator;

    // Takes over the ids (leaving the pool's empty string) and the array (leaving it empty).
    __attribute__((always_inline)) UnkRecord60_241948(UnkRecord60_241948&& other) {
        for (u32 i = 0; i < 10; ++i)
            field_0x0[i] = other.field_0x0[i];
        id_0x28 = other.id_0x28;
        StringPoolEntry* empty = &g_string_pool->empty;
        other.id_0x28 = empty;
        id_0x30 = other.id_0x30;
        other.id_0x30 = empty;
        ids = other.ids;
        count = other.count;
        capacity = other.capacity;
        step = other.step;
        field_0x4c = other.field_0x4c;
        flags = other.flags;
        allocator = other.allocator;
        other.ids = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
};
static_assert(sizeof(UnkRecord60_241948) == 0x60, "UnkRecord60_241948 layout");
using UnkIdRecordMap = UnkIdMap<UnkRecord60_241948>;
void fn_7100e5a114(UnkIdRecordMap* self);              // frees the storage
__attribute__((noinline)) void fn_7100e59d18(UnkIdRecordMap* self, u32 capacity);

void fn_7100e59d18(UnkIdRecordMap* self, u32 capacity);
