#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkTU1730.h"
#include "types.h"

// What CanAnimationTrackAcceptRequest (fn_710070df40) and fn_710070dffc are given. Built with the global blend time and
// start (g_action_blend_time_zero, g_anim_time_ref_start), -1 at +0x2c and all timeline layers.
struct UnkAnimRequest {
    void* field_0x0;
    UnkFlags_7101176ea8 flags;
    ActionBlendTime field_0x10;
    AnimTimeRef field_0x20;
    s32 field_0x2c;
    UnkFlags_7101176ea8 layers;

    UnkAnimRequest()
        : field_0x0(nullptr), flags(0), field_0x10(g_action_blend_time_zero), field_0x20(g_anim_time_ref_start),
          field_0x2c(-1), layers(base::global::timeline::AllLayers().bits) {}
    UnkAnimRequest(void* a, UnkFlags_7101176ea8 f)
        : field_0x0(a), flags(f), field_0x10(g_action_blend_time_zero), field_0x20(g_anim_time_ref_start),
          field_0x2c(-1), layers(base::global::timeline::AllLayers().bits) {}
};
static_assert(__builtin_offsetof(UnkAnimRequest, field_0x10) == 0x10, "layout");
static_assert(__builtin_offsetof(UnkAnimRequest, field_0x2c) == 0x2c, "layout");
