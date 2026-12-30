#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The first 0x2c bytes of CSamusMovementState::CParams (reflected/CSamusMovementState/CParams.h). The copy
// assignments of the classes derived from it (fn_71009a3048, fn_71009af428) keep the vtable and copy +0x8 to +0x2c in
// one block. Polymorphic, so a derived class reuses its tail padding (+0x2c). Views of the whole class:
// UnkSamusMovementParams (game/CSamusMovementState/UnkSamusMovementParams.h), UnkStateParams (game/UnkStateParams.h),
// UnkMoveSpeedParams (game/UnkMoveSpeedParams.h), UnkParams_7101a22cb8 (game/UnkParams_7101a22cb8.h),
// UnkParams_710032d684 (game/UnkParams_710032d684.h), UnkInteractParams (game/UnkInteractRequest.h) and
// UnkGroundRequest_l99db00 (game/UnkGroundRequest_l99db00.h).
struct UnkParamsBase_71009a3048 {
    virtual void vf0();
    void* field_0x8;
    void* field_0x10;
    void* field_0x18;
    void* field_0x20;
    u32 field_0x28;
};
