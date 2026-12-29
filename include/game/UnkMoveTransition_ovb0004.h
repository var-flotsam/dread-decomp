#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/UnkDesc16_ovb0004.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkMoveTransition_ovb0004 {
    s64 id;
    UnkDesc16_ovb0004 desc;
    AnimTimeRef blend;
    u32 field_0x24;
    u32 layers;

    UnkMoveTransition_ovb0004(UnkDesc16_ovb0004 d, AnimTimeRef b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), layers(m) {}
    UnkMoveTransition_ovb0004()
        : UnkMoveTransition_ovb0004(*reinterpret_cast<const UnkDesc16_ovb0004*>(&g_action_blend_time_default),
                                    g_anim_time_ref_start,
                                    base::global::timeline::AllLayers().bits) {}
};
static_assert(sizeof(UnkMoveTransition_ovb0004) == 0x30, "layout");
