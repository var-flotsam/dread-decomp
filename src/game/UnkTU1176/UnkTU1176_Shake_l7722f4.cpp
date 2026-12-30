// UnkTU1176: eases the central unit's effect strength toward the one fn_71007724c4 asks for and hands it
// to the render manager's pass parameters, unless the unit's mode or the sub-area manager holds it back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2577.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

static inline UnkSubAreaMgr_b190* GetManager_l7722f4() {
    if (!g_unk_7101d47360) {
        UnkManager* manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_b190*>(g_unk_7101d47360);
}

// A value that moves to its target over a time.
struct UnkEasedValue_l7722f4 {
    f32 current;
    f32 target;
    u8 pad_0x8[8];
    f32 time;

    void SetTarget(const f32& value) {
        if (value != target) {
            target = value;
            time = 0.0f;
        }
    }

    static f32 Mix(f32 from, f32 to, f32 t) {
        if (t >= 1.0f)
            return to;
        if (t < 0.0f)
            return from;
        const f32 kept = from * (1.0f - t);
        return to * t + kept;
    }

    void Update(f32 dt) {
        if (target != current) {
            if (time <= 0.0f)
                current = target;
            else if (dt > 0.0f)
                current = Mix(current, target, (dt <= 0.0f ? 0.0f : (time <= dt ? time : dt)) / time);
        }
    }
};

struct UnkCentralUnit_l7722f4 {
    u8 pad_0x0[0x3f0];
    u32 mode;
    u8 pad_0x3f4[0x958 - 0x3f4];
    UnkEasedValue_l7722f4 strength;
};
static_assert(__builtin_offsetof(UnkCentralUnit_l7722f4, strength) == 0x958, "layout");

struct UnkEffectTunable_l7722f4 {
    u8 pad_0x0[0x74];
    bool enabled;
};

void fn_71007724c4(UnkCentralUnit* unit, f32* level, f32* scale);

void fn_71007722f4(UnkCentralUnit_b46a2* unit, f32 dt) {
    auto* self = reinterpret_cast<UnkCentralUnit_l7722f4*>(unit);
    const u32 ready = GetManager_l7722f4()->field_0x110;
    GetManager_l7722f4();
    if (self->mode == 1 || (dt > -0.001f && ready != 0))
        return;
    f32 strength = 0.0f;
    f32 scale = 1.0f;
    fn_71007724c4(reinterpret_cast<UnkCentralUnit*>(self), &strength, &scale);
    self->strength.SetTarget(strength);
    self->strength.Update(dt);
    const f32 shown =
        reinterpret_cast<const UnkEffectTunable_l7722f4&>(g_tunable_emmy_ai_component).enabled ? self->strength.current : 0.0f;
    fn_7100219294(g_unk_7101d47300, 0x0b3b14aea1e3e17f, &shown, 0);
    fn_7100219294(g_unk_7101d47300, 0x9ad56a86fea3f8d7, &scale, 0);
}
