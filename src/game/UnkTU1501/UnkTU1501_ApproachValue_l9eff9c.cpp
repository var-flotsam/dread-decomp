// Unit 1501 (CSamusMovement): moves the value at +0x5324 towards its target at +0x5328 (or straight onto it when
// `snap` is set), at half the rate while running and paused or boosting. Names and layouts are placeholders.
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkXformNode.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkLegNode;

// The current mode (+0x2d08): its kind at +0x10 (0xf when there is none).
struct UnkSamusMode {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkSamusMovement {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0xf0];
    WeakHandle* field_0x128;  // a target
    u8 pad_0x130[0x24];
    f32 field_0x154[3];  // a direction
    u8 pad_0x160[0x248];
    bool field_0x3a8;
    u8 pad_0x3a9[0x295f];
    UnkSamusMode* mode;
    u8 pad_0x2d10[0x448];
    f32 field_0x3158;
    u8 pad_0x315c[0x40c];
    f32 field_0x3568;
    u8 pad_0x356c[0x1cf4];
    u8 timer[0xb0];  // +0x5260 (fn_710002fa90 restarts it, fn_710002fb70 tests it)
    u32 field_0x5310;
    u8 pad_0x5314[0x10];
    u32 field_0x5324;
    u32 field_0x5328;
    base::math::Vector3 field_0x532c;  // the two leg positions (reset to g_unk_710164779c)
    base::math::Vector3 field_0x5338;
    u8 pad_0x5344[0x124];
    UnkLegNode* legs[2];
};
static_assert(__builtin_offsetof(UnkSamusMovement, field_0x5324) == 0x5324, "layout");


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

inline f32 MoveToward(const f32& value, const f32& target, f32 step) {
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
        return MoveToward(approach.value, approach.target, (paused || boosting ? 200.0f : 400.0f) * dt);
    return MoveToward(approach.value, approach.target, dt * 400.0f);
}

void fn_71009eff9c(UnkSamusMovement* self, bool snap, f32 dt) {
    UnkApproach_l9eff9c& approach = reinterpret_cast<UnkApproach_l9eff9c&>(self->field_0x5324);
    if (snap) {
        approach.value = approach.target;
        return;
    }
    approach.value = IsNear(approach.value, approach.target) ? approach.target : NextValue(self, approach, dt);
}
