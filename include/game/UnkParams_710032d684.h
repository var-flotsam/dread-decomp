#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkParams_7101a22cb8.h"
#include "game/UnkSplitInsertRequest.h"
#include "types.h"

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it. Other views:
// UnkParams_7101a22cb8 (game/UnkParams_7101a22cb8.h), with the last 12 bytes as words, and UnkMoveSpeedParams
// (game/UnkMoveSpeedParams.h), with an ActionInsertRequest as its request.
struct UnkParams_710032d684 {
    void* vtable;
    UnkSplitInsertRequest request;  // 0x8
    u32 field_0x38;
    base::math::Vector3 field_0x3c;

    explicit UnkParams_710032d684(void* derived_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(DefaultSplitInsertRequest()),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_710032d684) == 0x48, "UnkParams_710032d684 layout");
