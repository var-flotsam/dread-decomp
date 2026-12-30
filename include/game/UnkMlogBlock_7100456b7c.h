#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// The block fn_7100456b7c takes: UnkMlogMessage_b42a1 (game/UnkMlogMessage_b42a1.h) with the first word given.
struct UnkMlogBlock_7100456b7c {
    u32 field_0x0;
    base::global::CStrId id;
    base::global::CRntVector<base::UnkStrIdMember> ids;

    UnkMlogBlock_7100456b7c(u32 a, const base::global::CStrId& i) : field_0x0(a), id(i), ids(0xc) {}
    inline ~UnkMlogBlock_7100456b7c() { ids.Free(); }
};
