#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStaticInitIds.h"
#include "types.h"

// A unit's statics as its static initialiser sees them: the header ids, eight string ids, then, at 0x60, the start of
// an object it passes to fn_710009ec00.
struct UnkStatics_71006bcc90 {
    unk_static_init::HeaderIds ids;
    base::global::StrIdBase field_0x18;
    base::global::StrIdBase field_0x20;
    base::global::StrIdBase field_0x28;
    base::global::StrIdBase field_0x30;
    base::global::StrIdBase field_0x38;
    base::global::StrIdBase field_0x40;
    base::global::StrIdBase field_0x48;
    base::global::StrIdBase field_0x50;
    u8 pad_0x58[0x8];
    u8 field_0x60[8];
};
static_assert(sizeof(UnkStatics_71006bcc90) == 0x68, "UnkStatics_71006bcc90 layout");
