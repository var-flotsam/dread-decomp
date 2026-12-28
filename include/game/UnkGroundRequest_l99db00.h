#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/ActionInsertRequest.h"
#include "game/AnimTime.h"
#include "game/UnkGroundRequestBase_l99db00.h"
#include "game/UnkGroundSpeed_l99db00.h"
#include "types.h"

struct UnkGroundRequest_l99db00 : UnkGroundRequestBase_l99db00 {
    ActionInsertRequest params;    // 0x8
    u32 mode;                      // 0x38
    UnkGroundSpeed_l99db00 speed;  // 0x3c
    u32 field_0x44;

    UnkGroundRequest_l99db00(const ActionBlendTime& time, const AnimTimeRef& start)
        : params(time, start, base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed = UnkGroundSpeed_l99db00();
        field_0x44 = 0;
        vtable = g_unk_7101a22ce8 + 0x10;
    }
};
static_assert(__builtin_offsetof(UnkGroundRequest_l99db00, mode) == 0x38, "layout");
