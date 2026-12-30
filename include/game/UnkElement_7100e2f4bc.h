#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkCopiedAssetRef.h"
#include "types.h"

// Three words copied one by one (a user-written copy, as of a vector).
struct UnkTriple_7100e2f4bc {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkTriple_7100e2f4bc(const UnkTriple_7100e2f4bc& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8) {}
};

struct UnkIdPathRef_7100e2f4bc {
    base::global::CStrId id;
    base::global::CFilePathStrId path;
    UnkCopiedAssetRef ref;
};

// What fn_7100e2f4bc and fn_7100e2fba4 copy (UnkEntry_le2fa5c in game/UnkEntry_le2fa5c.h is another view of it).
struct UnkElement_7100e2f4bc {
    UnkTriple_7100e2f4bc field_0x0;
    f32 field_0xc[7];
    bool field_0x28;
    UnkIdPathRef_7100e2f4bc field_0x30[3];
};
static_assert(sizeof(UnkElement_7100e2f4bc) == 0x78, "UnkElement_7100e2f4bc layout");
