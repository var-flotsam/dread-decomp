// Unit 1501 (CSamusMovement): moves the value at +0x5324 towards its target at +0x5328 (or straight onto it when
// `snap` is set), at half the rate while running and paused or boosting.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "game/UnkSamusMovement.h"
#include "types.h"

struct UnkApproach_l9eff9c {
    f32 value;   // +0x5324
    f32 target;  // 0x5328
};


struct UnkModes_l9eff9c {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
};

inline f32 MoveToward_l9eff9c(const f32& value, const f32& target, f32 step) {
    if (target > value) {
        const f32 next = step + value;
        return target < next ? target : next;
    }
    const f32 next = value - step;
    return target > next ? target : next;
}

inline f32 NextValue(UnkSamusMovement* self, const UnkApproach_l9eff9c& approach, f32 dt) {
    const bool running = fn_710117b348(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), fn_7100d25ea8()) && self->field_0x128 &&
                         self->field_0x128->target;
    const bool paused = fn_7100df5740(g_unk_7101d47310);
    auto* modes = reinterpret_cast<UnkModes_l9eff9c*>(g_unk_7101d47310);
    const bool boosting =
        (modes->field_0xc8 != 0 || modes->field_0x10c) && modes->field_0xc4 && !modes->field_0xc6;
    if (running)
        return MoveToward_l9eff9c(approach.value, approach.target, (paused || boosting ? 200.0f : 400.0f) * dt);
    return MoveToward_l9eff9c(approach.value, approach.target, dt * 400.0f);
}

void fn_71009eff9c(UnkSamusMovement* self, bool snap, f32 dt) {
    UnkApproach_l9eff9c& approach = reinterpret_cast<UnkApproach_l9eff9c&>(self->field_0x5324);
    if (snap) {
        approach.value = approach.target;
        return;
    }
    approach.value = IsNear(approach.value, approach.target) ? approach.target : NextValue(self, approach, dt);
}
