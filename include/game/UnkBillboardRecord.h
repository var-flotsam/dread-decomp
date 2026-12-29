#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "types.h"

// A billboard record: an id, a flag and four arrays. src/game/UnkTU2562/fn_7100e22a74.cpp has a private
// UnkBillboardRecord over other element types; this one is named apart from it.
struct UnkBillboardArraysRecord {
    base::global::CStrId id;
    bool field_0x8;
    base::global::CRntVector<base::math::Vector3> offsets;  // 0x10
    base::global::CRntVector<f32> scales;                   // 0x38
    base::global::CRntVector<u8> flags;                     // 0x60
    base::global::CRntVector<f32> alphas;                   // 0x88

    UnkBillboardArraysRecord()
        : id(g_empty_text, true), field_0x8(false), offsets(0xf), scales(0xf), flags(0xf), alphas(0xf) {}
    ~UnkBillboardArraysRecord() {
        alphas.Free();
        flags.Free();
        scales.Free();
        offsets.Free();
    }
};
static_assert(sizeof(UnkBillboardArraysRecord) == 0xb0, "UnkBillboardArraysRecord layout");
