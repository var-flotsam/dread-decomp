#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "types.h"

// The values a curve runs between and how long it takes.
struct UnkCurveRange {
    f32 off_value = 1.0f;
    f32 on_value = 1.0f;
    f32 duration = 1.0f;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings {
    UnkCurveRange range;
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;
    u32 mode = 0;
};
static_assert(sizeof(UnkCurveSettings) == 0x80, "UnkCurveSettings layout");

// A curve's string of modifier letters, built from the empty text.
struct UnkCurveText {
    u8 unk_0x0[0x30];

    UnkCurveText() {
        CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(this), g_empty_text);
    }
};

// A curve at rest (UnkTimedCurve's layout, with its string whole).
struct UnkRestingCurve {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    u32 field_0x14;
    UnkCurveText modifiers;
    f32 end = 0.0f;
};
static_assert(sizeof(UnkRestingCurve) == 0x4c, "UnkRestingCurve layout");
