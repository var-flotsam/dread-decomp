#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkMoveSpeedParams.h"
#include "types.h"

extern void* g_unk_7101a22c88[];

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkParams_7101a22c88 : UnkMoveSpeedParams {
    base::math::Vector3 field_0x48;
    base::math::Vector3 field_0x54;
    base::math::Vector3 field_0x60;
    void* field_0x70;
    base::math::Vector3 field_0x78;
    UnkSegment2D segment;  // 0x84
    u32 field_0x98;
    u32 field_0x9c;

    explicit UnkParams_7101a22c88(const base::math::CVector2D& point)
        : UnkMoveSpeedParams(&g_unk_7101a22c88[2]),
          field_0x48(0.0f, 0.0f, 0.0f),
          field_0x54(0.0f, 0.0f, 0.0f),
          field_0x60(0.0f, 0.0f, 0.0f),
          field_0x70(nullptr),
          field_0x78(0.0f, 0.0f, 0.0f),
          segment(point, point) {
        field_0x98 = 0xffffffff;
        field_0x9c = 0xffffffff;
    }
};
static_assert(__builtin_offsetof(UnkParams_7101a22c88, segment) == 0x84, "layout");
static_assert(sizeof(UnkParams_7101a22c88) == 0xa0, "layout");
