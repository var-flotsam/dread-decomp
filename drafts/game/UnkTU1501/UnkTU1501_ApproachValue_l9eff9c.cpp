// CSamusMovement's unit (unit 1501): moves the value at +0x5324 towards its target at +0x5328 (or straight onto
// it when `snap` is set), at a rate that is lower while running with a target and the speed booster is up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkActor_l9eff9c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;  // 0x220
};

struct UnkApproach_l9eff9c {
    f32 value;   // 0x5324
    f32 target;  // 0x5328
};

struct UnkMovement_l9eff9c {
    u8 pad_0x0[0x30];
    UnkActor_l9eff9c* actor;  // 0x30
    u8 pad_0x38[0xf0];
    WeakHandle* field_0x128;  // 0x128
    u8 pad_0x130[0x51f4];
    UnkApproach_l9eff9c approach;  // 0x5324
};
static_assert(__builtin_offsetof(UnkMovement_l9eff9c, field_0x128) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkMovement_l9eff9c, approach) == 0x5324, "layout");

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

static inline bool Near(f32 a, f32 b) {
    return b >= a - 0.001f && b <= a + 0.001f;
}

static inline f32 MoveToward(const UnkApproach_l9eff9c* approach, f32 step) {
    if (approach->target > approach->value) {
        f32 next = step + approach->value;
        return approach->target < next ? approach->target : next;
    }
    f32 next = approach->value - step;
    return approach->target > next ? approach->target : next;
}

void fn_71009eff9c(UnkMovement_l9eff9c* self, bool snap, f32 dt) {
    UnkApproach_l9eff9c* approach = &self->approach;
    if (snap) {
        approach->value = approach->target;
        return;
    }
    if (Near(approach->value, approach->target)) {
        approach->value = approach->target;
        return;
    }
    bool running = fn_710117b348(self->actor->field_0x220, fn_7100d25ea8()) && self->field_0x128 && self->field_0x128->target;
    bool paused = fn_7100df5740(g_unk_7101d47310);
    auto* modes = reinterpret_cast<UnkModes_l9eff9c*>(g_unk_7101d47310);
    bool booster = (modes->field_0xc8 != 0 || modes->field_0x10c) && modes->field_0xc4 && !modes->field_0xc6;
    if (running)
        approach->value = MoveToward(approach, (paused || booster ? 200.0f : 400.0f) * dt);
    else
        approach->value = MoveToward(approach, dt * 400.0f);
}
