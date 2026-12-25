#pragma once
// The boss AI component as CBossAIComponent's unit (tools/tu_map.py unit 549) reads it: the combat start
// (fn_71003b0300's caller) and the "boss discovered" flag (fn_71003b0300).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/StringPool.h"
#include "game/UnkLifeHolder.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The component's owner, and the actor a target links to: its name at 0x30, its life holder at 0x1b8.
struct UnkBossActor_l3b0754 {
    u8 pad_0x0[0x30];
    base::global::StringPoolEntry* name;  // 0x30
    u8 pad_0x38[0x1b8 - 0x38];
    UnkLifeHolder* holder;  // 0x1b8
};

struct UnkBossTarget_l3b0754 : base::RefCounted {
    UnkBossActor_l3b0754* actor;
};

struct UnkBossSettings_l3b0754 {
    u8 pad_0x0[0x50c];
    bool field_0x50c;
    u8 pad_0x50d[0x513 - 0x50d];
    bool field_0x513;
};

struct UnkBossAI_l3b0754 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBossActor_l3b0754* owner;  // 0x30
    u8 pad_0x38[0x14808 - 0x38];
    bool field_0x14808;
    u8 pad_0x14809[0x148d8 - 0x14809];
    bool active;
    u8 pad_0x148d9[3];
    u32 field_0x148dc;
    bool field_0x148e0;
    u8 pad_0x148e1[0x14908 - 0x148e1];
    UnkBossSettings_l3b0754* settings;
    u8 pad_0x14910[0x14918 - 0x14910];
    u8 source[0x28];
    u32 state;
    u8 pad_0x14944[4];
    base::CountedRef handle;
    base::global::StringPoolEntry* combat_id;

    // vf_0x2d8: whether the boss is busy.
    bool IsBusy() {
        typedef bool (*BusyFn)(UnkBossAI_l3b0754*);
        return reinterpret_cast<BusyFn>(vtable[0x2d8 / 8])(this);
    }

    // The target behind the actor reference, resolving it first in state 1.
    UnkBossTarget_l3b0754* Target() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return static_cast<UnkBossTarget_l3b0754*>(handle.ptr);
    }
};
static_assert(__builtin_offsetof(UnkBossAI_l3b0754, field_0x14808) == 0x14808, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3b0754, combat_id) == 0x14950, "layout");

// Marks the boss discovered in the game manager's blackboards and sets field_0x14808.
void fn_71003b0300(UnkBossAI_l3b0754* self);
