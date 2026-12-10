// CTakumakuAIComponent: per-frame update of an eased blend value: a countdown starts a new blend toward zero
// (its speed picked by the playing animation), the value is eased with sines and pushed out.
// Names and layouts are placeholders.
#include "types.h"
#include "game/CAnimationComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkAnimationComponent.h"

extern "C" float sinf(float);

struct UnkTakumakuOwner_l6d51a4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x2c8 - 0x228];
    UnkFrostbiteComponent* frozen;
};

struct UnkTakumakuParams_l6d51a4 {
    u8 pad_0x0[0x624];
    f32 field_0x624;
    u8 pad_0x628[0x630 - 0x628];
    f32 field_0x630;
};

struct UnkTakumakuBlend_l6d51a4 {
    UnkTakumakuParams_l6d51a4* params;
    u8 pad_0x8[0x80 - 0x8];
    f32 timer;
    f32 speed;
    f32 target;
    f32 current;

    void FadeOut(f32 fadeSpeed) {
        timer = -1.0f;
        speed = fadeSpeed;
        target = 0.0f;
    }
};

struct UnkTakumakuAI_l6d51a4 {
    u8 pad_0x0[0x30];
    UnkTakumakuOwner_l6d51a4* owner;
    u8 pad_0x38[0x146c8 - 0x38];
    UnkTakumakuBlend_l6d51a4 blend;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; not proved under rules 13 of tools/equiv_test.py: at the call to 0x71006d6038 the two builds may differ in v1, which that callee's bound may read and its estimate does not, so the test is inconclusive.
void fn_71006d51a4(UnkTakumakuAI_l6d51a4* self, f32 dt) {
    UnkAnimationComponent* animation;
    UnkTakumakuOwner_l6d51a4* owner = self->owner;
    if (owner) {
        animation = owner->animation;
        UnkFrostbiteComponent* frozen = owner->frozen;
        if (frozen && fn_71007f9f20(frozen) && !fn_71007f9fd0(frozen)) {
            return;
        }
    } else {
        animation = nullptr;
    }

    const f32 eps = 0.001f;
    UnkTakumakuBlend_l6d51a4& blend = self->blend;
    if (blend.timer > eps) {
        blend.timer -= dt;
        if (blend.timer <= eps) {
            if (animation && fn_710117ae38(animation, 0x33cb81bf00f5b762ull, false)) {
                blend.FadeOut(blend.params->field_0x624);
            } else {
                blend.FadeOut(blend.params->field_0x630);
            }
        }
    }

    f32 target = blend.target;
    f32 current = blend.current;
    if (!(current + eps >= target && current - eps <= target)) {
        f32 t = blend.speed * dt;
        f32 value;
        if (t >= 1.0f) {
            value = target;
        } else if (t < 0.0f) {
            value = current;
        } else {
            f32 angle = t * 1.5707964f;
            value = current * (1.0f - sinf(angle)) + target * sinf(angle);
        }
        current = value;
        blend.current = value;
    }
    // The same component, in the layer weight's setter's layout.
    fn_71006d6038(reinterpret_cast<UnkTakumakuLayer_b0012*>(self), current);

    if (blend.current < eps) {
        if (animation) {
            fn_7101177a70(animation, 0xbb2ee0d16add63b8ull);
        }
        blend.current = 0.0f;
    }
}
