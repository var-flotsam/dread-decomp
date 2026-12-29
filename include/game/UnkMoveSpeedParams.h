#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkMoveSpeedParams {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    base::math::Vector3 speed;    // 0x3c

    explicit UnkMoveSpeedParams(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkMoveSpeedParams) == 0x48, "UnkMoveSpeedParams layout");
