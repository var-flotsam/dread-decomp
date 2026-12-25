// CCharClassWaterPoolComponent (unit 1396): for every 0x48-byte entry whose level is set and not above the
// pool's level, resolves the entry's lazy handle and passes what it names to fn_71007e66bc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"

struct UnkWaterTarget;

// A callback set (vtable 0x7101a33fa0 over the base 0x7101a20998) with a lazily resolved handle.
struct UnkWaterSet {
    void* vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef handle;           // 0x38

    UnkWaterSet() : vtable(&g_unk_7101a20998[2]), callbacks(), state(0) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
    }

    void* Object() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&callbacks);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        auto* counted = static_cast<UnkCountedWater_b51*>(handle.ptr);
        return counted ? counted->field_0x10 : nullptr;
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

    // Value-initialises the elements up to `n`.
    void Construct(u32 n) {
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkWaterLevelEntry();
        count = n;
    }

    // Declared `inline` as CRntVector::GrowAt is: the hint inlines it.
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

struct UnkWaterLevelPool {
    u8 pad_0x0[0xc90];
    UnkWaterLevelVector entries;  // 0xc90
};

static inline bool Near(f32 a, f32 b, f32 epsilon) {
    return a - epsilon <= b && b <= a + epsilon;
}

void fn_71009088dc(UnkWaterLevelPool* self) {
    for (u32 i = 0; i < self->entries.count; ++i) {
        if (Near(self->entries.data[i].level, -1.0f, 0.001f))  // the level is unset
            continue;
        f32 current = fn_7100902abc(self);
        if (!(current <= self->entries.GrowAt(i).level))
            continue;
        if (UnkWaterTarget* target = fn_710089a1b0(self->entries.GrowAt(i).set.Object()))
            fn_71007e66bc(target);
    }
}
