#pragma once

// One of CPlayerInfo's input presets (what fn_7100f08b18 fills): a name and pairs of masks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMaskPair_lf0f574 {  // vtable g_unk_7101caa490
    u32 field_0x8;
    u32 field_0xc;

    UnkMaskPair_lf0f574(u32 a, u32 b) : field_0x8(a), field_0xc(b) {}
    virtual ~UnkMaskPair_lf0f574() {}
};

struct UnkInputPreset_lf0f574 {
    void** vtable;
    base::global::CStrId name;
    base::global::CRntVector<UnkMaskPair_lf0f574> pairs;

    UnkInputPreset_lf0f574() asm("fn_7100f0f574");
    inline void SetName(const char* text) { name.ReleaseAndTake(base::global::CStrId(text, true)); }
    inline void Add(const UnkMaskPair_lf0f574& pair) { pairs.PushBackCopy(pair); }
};
