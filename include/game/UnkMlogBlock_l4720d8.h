#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// The ids at +0x10 of an UnkMlogBlock_l4720d8, freed with it.
struct UnkMlogIds_l4720d8 : base::global::CRntVector<base::UnkStrIdMember> {
    using Base = base::global::CRntVector<base::UnkStrIdMember>;

    UnkMlogIds_l4720d8() : Base(0xc) {}
    UnkMlogIds_l4720d8(UnkMlogIds_l4720d8&& other) = default;
    ~UnkMlogIds_l4720d8() { Free(); }
};

// The block fn_7100456b7c takes, with a constructor that takes the id by value and a move. UnkMlogMessage_b42a1
// (game/UnkMlogMessage_b42a1.h) and UnkMlogBlock_7100456b7c (game/UnkMlogBlock_7100456b7c.h) are other views.
struct UnkMlogBlock_l4720d8 {
    u32 field_0x0;
    base::global::CStrId id;
    UnkMlogIds_l4720d8 ids;

    UnkMlogBlock_l4720d8(base::global::CStrId i) : field_0x0(0), id(i) {}
};
