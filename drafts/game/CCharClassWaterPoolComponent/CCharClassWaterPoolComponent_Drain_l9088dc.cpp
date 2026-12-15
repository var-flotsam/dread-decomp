// CCharClassWaterPoolComponent (unit 1396): for every 0x48-byte entry whose level is set and not above the
// pool's current level, resolves the entry's lazy handle and passes what it names to fn_71007e66bc.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkWaterTarget;
void fn_71007e66bc(UnkWaterTarget* target);

// A callback set (vtable 0x7101a33fa0 over the base 0x7101a20998) with a lazily resolved handle.
struct UnkWaterSet {
    void** vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef handle;           // 0x38

    UnkWaterSet() : vtable(&g_unk_7101a20998[2]), callbacks(), state(0) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
    }
};

// The set with a level; value-initialised when the array grows.
struct UnkWaterLevelEntry {
    UnkWaterSet set;
    f32 level = -1.0f;  // 0x40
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

    // Declared `inline` as CRntVector::GrowAt is: the hint inlines it.
    inline UnkWaterLevelEntry& GrowAt(u64 index) {
        if (grow_on_access && index >= count) {
            u32 cap = capacity;
            if (index >= cap && step != 0)
                cap = ((u32)index / step + 1) * step;
            Reserve(cap);
            Reserve(index + 1);
            for (u32 j = count; j < index + 1; ++j)
                new (&data[j]) UnkWaterLevelEntry();
            count = index + 1;
        }
        return data[index];
    }
};

struct UnkWaterLevelPool {
    u8 pad_0x0[0xc90];
    UnkWaterLevelVector entries;  // 0xc90
};

void fn_71009088dc(UnkWaterLevelPool* self) {
    for (u64 i = 0; i < self->entries.count; ++i) {
        f32 level = self->entries.data[i].level;
        f32 low = level - 0.001f;
        f32 high = level + 0.001f;
        if (high >= -1.0f && low <= -1.0f)  // the level is unset (-1)
            continue;
        f32 current = fn_7100902abc(self);
        if (current > self->entries.GrowAt(i).level)
            continue;
        UnkWaterSet& entry = self->entries.GrowAt(i).set;
        if (entry.state == 1) {
            {
                UnkRef fresh = fn_7100353be8(&entry.callbacks);
                fn_710031d208(&entry.handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            entry.state = 2;
        }
        auto* c = static_cast<UnkCountedWater_b51*>(entry.handle.ptr);
        if (UnkWaterTarget* target = fn_710089a1b0(c ? c->field_0x10 : nullptr))
            fn_71007e66bc(target);
    }
}
