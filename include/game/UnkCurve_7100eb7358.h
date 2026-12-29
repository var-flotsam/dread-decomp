#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCurveSettings.h"
#include "types.h"

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkCurve_7100eb7358 {
    UnkTimedCurve curve;
    UnkCurveRange range;                                  // 0x50
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;    // 0x60
    u32 mode;                                             // 0xc8
    u8 pad_0xcc[4];
    f32 value;     // 0xd0
    bool forward;  // 0xd4
    bool on;       // 0xd5

    // Takes `settings`; returns false only when the on value stays and CRntString_KeysDiffer holds for the
    // modifiers.
    bool Set(const UnkCurveSettings& settings) {
        bool same = settings.range.on_value == range.on_value &&
                    CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str());
        range = settings.range;
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return !same;
    }
};
static_assert(__builtin_offsetof(UnkCurve_7100eb7358, on) == 0xd5, "UnkCurve_7100eb7358 layout");
