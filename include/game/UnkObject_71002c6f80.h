#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkQueryNodeList.h"
#include "game/UnkQueryRef_l696088.h"
#include "game/UnkTU394.h"
#include "types.h"

// Built by fn_71002c6f80 from an actor and the object at +0x1168 of its AI component.
struct UnkObject_71002c6f80 {
    UnkQueryRef_l696088 ref;
    f32 field_0x8;
    f32 field_0xc;
    u8 pad_0x10[0x9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkQueryNodeList nodes;  // 0x28

    UnkObject_71002c6f80(UnkActor* actor, void* b) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, b);
    }
};
static_assert(__builtin_offsetof(UnkObject_71002c6f80, nodes) == 0x28, "layout");
