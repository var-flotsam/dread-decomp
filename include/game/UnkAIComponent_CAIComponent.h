#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIPathFollower.h"
#include "game/UnkNavMeshHit.h"
#include "types.h"

struct UnkAIComponentVtbl;
struct UnkAIPathFlags;
struct UnkActor;

// The AI component as fn_7101103080 takes it. UnkAIComponent (game/UnkAIComponent.h), UnkAIComponent_7100362938
// (game/UnkAIComponent_7100362938.h) and UnkTU2702Component (game/UnkTU2702Component.h) are other views.
struct UnkAIComponent_CAIComponent {
    UnkAIComponentVtbl* vtable;
    u8 pad_0x8[0x28];
    UnkActor* field_0x30;
    u8 pad_0x38[0x30];
    UnkAIPathFollower field_0x68;
    u8 pad_0x98[0x1568];
    UnkNavMeshHit field_0x1600;
    u8 pad_0x160c[0x4];
    UnkAIPathFlags* field_0x1610;
};
static_assert(__builtin_offsetof(UnkAIComponent_CAIComponent, field_0x68) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkAIComponent_CAIComponent, field_0x1600) == 0x1600, "layout");
static_assert(__builtin_offsetof(UnkAIComponent_CAIComponent, field_0x1610) == 0x1610, "layout");
