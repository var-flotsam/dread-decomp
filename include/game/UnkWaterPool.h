#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/PropertyBlackboardIds.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkCollisionObject;
struct UnkCollisionShape;
struct WeakHandle;

struct UnkWaterSet {  // vtable g_unk_7101a33fa0
    void* vtable;
    OwnedErasedValueVector path;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef handle;           // 0x38

    UnkWaterSet() : vtable(&g_unk_7101a20998[2]), path(), state(0) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
    }

    UnkCountedWater_b51* Counted() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&path);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCountedWater_b51*>(handle.ptr);
    }

    void* Object() {
        UnkCountedWater_b51* counted = Counted();
        return counted ? counted->field_0x10 : nullptr;
    }
};

struct UnkWaterLevelEntry {
    UnkWaterSet set;
    f32 field_0x40 = -1.0f;
};
static_assert(sizeof(UnkWaterLevelEntry) == 0x48);

struct UnkWaterLevelVector {
    UnkWaterLevelEntry* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_710090d00c(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), n); }

    void Construct(u32 n) {
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkWaterLevelEntry();
        count = n;
    }

    inline UnkWaterLevelEntry& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 cap = capacity;
            if (cap <= index && step != 0)
                cap = (index / step + 1) * step;
            Reserve(cap);
            u32 n = index + 1;
            Reserve(n);
            Construct(n);
        }
        return data[index];
    }
};

struct UnkWaterOwner {
    u8 pad_0x0[0x30];
    base::global::CStrId field_0x30;
    u8 pad_0x38[0x2b0];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkWaterOwner, timeline) == 0x2e8, "layout");

struct UnkWaterPool {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkWaterOwner* owner;  // 0x30
    u8 pad_0x38[0xba8];
    bool field_0xbe0;
    u8 pad_0xbe1[0xa7];
    WeakHandle* field_0xc88;
    UnkWaterLevelVector entries;  // 0xc90
    u64 field_0xcb8;
    base::reflection::PropertyBlackboardIds field_0xcc0;
    s32 field_0xcf8;
    s32 field_0xcfc;
    base::global::CRntVector<f32> field_0xd00;
    base::global::CStrId field_0xd28;
    bool field_0xd30;
    UnkCollisionObject* field_0xd38;
    UnkCollisionShape* field_0xd40;
    bool field_0xd48;
};
static_assert(__builtin_offsetof(UnkWaterPool, field_0xc88) == 0xc88, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, entries) == 0xc90, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, field_0xcc0) == 0xcc0, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, field_0xcf8) == 0xcf8, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, field_0xd00) == 0xd00, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, field_0xd38) == 0xd38, "layout");
static_assert(__builtin_offsetof(UnkWaterPool, field_0xd48) == 0xd48, "layout");
