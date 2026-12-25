// CCharClassWaterPoolComponent (unit 1396): restores the pool from the current scenario's blackboard section: reads
// the stored move count and, for each entry's object, plays its "move", "move2", ... animations up to that count
// and passes the matching hashes on to the object's timeline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string>

#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTU57.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

extern UnkProperty g_unk_7172734638;

namespace {

// A callback set (vtable 0x7101a33fa0 over the base 0x7101a20998) with a lazily resolved handle.
struct WaterSet {
    void* vtable;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30
    base::CountedRef handle;           // 0x38

    WaterSet() : vtable(&g_unk_7101a20998[2]), callbacks(), state(0) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
    }

    UnkCountedWater_b51* Handle() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&callbacks);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkCountedWater_b51*>(handle.ptr);
    }
    void* Object() {
        UnkCountedWater_b51* counted = Handle();
        return counted ? counted->field_0x10 : nullptr;
    }
};

// The set with a level; value-initialised when the array grows.
struct WaterLevelEntry {
    WaterSet set;
    f32 level = -1.0f;  // 0x40
};
static_assert(sizeof(WaterLevelEntry) == 0x48, "layout");

struct WaterLevelVector {
    WaterLevelEntry* data;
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
            new (&data[i]) WaterLevelEntry();
        count = n;
    }

    inline WaterLevelEntry& GrowAt(u32 index) {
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

struct MoveTarget {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

struct PropertyValue {
    CStrId id;
    u64 field_0x8;
};

struct WaterPool {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0xc90 - 0x38];
    WaterLevelVector entries;  // 0xc90
    u8 pad_0xcb8[0xcd0 - 0xcb8];
    PropertyValue* values;  // 0xcd0
    u64* keys;              // 0xcd8
    u32 key_count;          // 0xce0
    u8 pad_0xce4[0xcf8 - 0xce4];
    s32 moves;        // 0xcf8
    s32 field_0xcfc;  // 0xcfc
    u8 pad_0xd00[0xd28 - 0xd00];
    CStrId on_moved;  // 0xd28: the script function told about the moves

    PropertyValue* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = key_count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};
static_assert(__builtin_offsetof(WaterPool, entries) == 0xc90, "layout");
static_assert(__builtin_offsetof(WaterPool, values) == 0xcd0, "layout");
static_assert(__builtin_offsetof(WaterPool, moves) == 0xcf8, "layout");
static_assert(__builtin_offsetof(WaterPool, on_moved) == 0xd28, "layout");

const u64 kActionKind = 0xf4061ff25a2163d6;

inline CBlackboard::CSection* CurrentSection(CBlackboard* blackboard) {
    CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    return fn_71010472e0(blackboard, section_id);
}

}  // namespace

void fn_7100908d30(void* component, CBlackboard* blackboard) {
    WaterPool* self = static_cast<WaterPool*>(component);
    CBlackboard::CSection* section = CurrentSection(blackboard);
    if (!section)
        return;
    if (!fn_7100395a30(section, self->Find(g_unk_7172734638), &self->moves))
        return;
    self->field_0xcfc = self->moves;
    for (u32 i = 0; i < self->entries.count; ++i) {
        void* animation = static_cast<MoveTarget*>(self->entries.data[i].set.Handle()->field_0x10)->animation;
        if (animation) {
            for (s32 move = 0; move <= self->moves; ++move) {
                CRntString name("move");
                if (move > 1)
                    CRntString_AppendCString(&name, std::to_string(move).c_str());
                u64 hash;
                fn_7100066630(&hash, &name);
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = 0;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, hash, kActionKind, &mode, &g_action_blend_time_default,
                                                      &g_anim_time_ref_start, &mask);
                f32 end = static_cast<f32>(fn_7101177da8(animation, kActionKind));
                fn_7101178010(animation, kActionKind, false, end);
                void* object = self->entries.GrowAt(i).set.Object();
                if (void* timeline = fn_71002b3b84(static_cast<UnkWeakTarget*>(object))) {
                    if (fn_71009c0e24(timeline, CStrId(name, true).data->Key()))
                        fn_71009c0f1c(timeline, CStrId(name, true).data->Key());
                }
            }
        }
        if (self->moves > 0)
            fn_7100000790(self->on_moved.Text(), "o", self->owner);
    }
}
