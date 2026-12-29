#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

struct UnkWords17 {
    u32 values[17];

    UnkWords17(const UnkWords17& other) {
        for (int i = 0; i < 17; ++i)
            values[i] = other.values[i];
    }
};

struct UnkIdRecord60 {
    u32 field_0x0;
    u32 field_0x4;
    base::global::CStrId id;
    UnkMovedStrId moved_id;
    UnkWords17 words;
    bool field_0x5c;
    bool field_0x5d;
    bool field_0x5e;
    bool field_0x5f;

    UnkIdRecord60(UnkIdRecord60&& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), id(other.id),
          moved_id(static_cast<UnkMovedStrId&&>(other.moved_id)), words(other.words), field_0x5c(other.field_0x5c),
          field_0x5d(other.field_0x5d), field_0x5e(other.field_0x5e), field_0x5f(false){}
};
static_assert(sizeof(UnkIdRecord60) == 0x60, "UnkIdRecord60 layout");
