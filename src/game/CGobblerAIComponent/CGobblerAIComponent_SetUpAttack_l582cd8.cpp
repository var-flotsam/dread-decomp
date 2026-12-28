// CGobblerAIComponent (unit 832): sets up an attack request after the base step, marking it for attack tracks and,
// in the custom-impulse track, giving it an impulse blended by distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassAttackTrack.h"
#include "reflected/CCharClassGobblerApplyCustomImpulseTrack.h"
#include "reflected/CCharClassMeleeTrack.h"
#include "types.h"

struct UnkGobblerActor_l582cd8 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x220 - 0x48];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGobblerParams_l582cd8 {
    u8 pad_0x0[0x600];
    base::math::CVector2D impulse_far;   // 0x600
    base::math::CVector2D impulse_near;  // 0x608
    f32 distance_min;                    // 0x610
    f32 distance_max;                    // 0x614
};

struct UnkGobblerAI_l582cd8 {
    u8 pad_0x0[0x30];
    UnkGobblerActor_l582cd8* owner;  // 0x30
    u8 pad_0x38[0x14700 - 0x38];
    UnkGobblerParams_l582cd8* params;  // 0x14700
};

struct UnkGobblerRequest_l582cd8 {
    u8 pad_0x0[0x18];
    bool field_0x18;
    u8 pad_0x19[0x54 - 0x19];
    base::math::CVector2D impulse;  // 0x54
    u8 pad_0x5c[0xc8 - 0x5c];
    u32 field_0xc8;  // 0xc8
};

inline base::math::CVector2D Lerp_l582cd8(base::math::CVector2D from, base::math::CVector2D to, f32 t) {
    f32 x = to.x;
    f32 y = to.y;
    if (!(t >= 1.0f)) {
        if (t < 0.0f) {
            x = from.x;
            y = from.y;
        } else {
            f32 rest = 1.0f - t;
            base::math::CVector2D kept = {from.x * rest, from.y * rest};
            base::math::CVector2D added = {to.x * t, to.y * t};
            x = kept.x + added.x;
            y = kept.y + added.y;
        }
    }
    return base::math::CVector2D{x, y};
}

inline f32 AtMostOne_l582cd8(f32 t) { return t >= 1.0f ? 1.0f : t; }

// The impulse to give at a distance.
struct UnkImpulseKey_l582cd8 {
    f32 distance;
    base::math::CVector2D impulse;

    UnkImpulseKey_l582cd8(f32 distance, base::math::CVector2D impulse) : distance(distance), impulse(impulse) {}
};

// Blends between two keys by how far `offset` reaches to either side, clamped to the two outside of them.
inline base::math::CVector2D Blend_l582cd8(f32 offset, const UnkImpulseKey_l582cd8& far,
                                           const UnkImpulseKey_l582cd8& near) {
    f32 share = (__builtin_fabsf(offset) - near.distance) / (far.distance - near.distance);
    return Lerp_l582cd8(near.impulse, far.impulse, share <= 0.0f ? 0.0f : AtMostOne_l582cd8(share));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100582cd8(UnkGobblerAI_l582cd8* self, UnkGobblerActor_l582cd8* target, UnkGobblerRequest_l582cd8* request) {
    fn_7101105c90(reinterpret_cast<UnkKraidAI2*>(self), target, reinterpret_cast<UnkKraidRequest*>(request));
    UnkAnimationComponent* animation = self->owner ? self->owner->animation : nullptr;
    UnkAnimationComponent* target_animation = target ? target->animation : nullptr;
    if (!animation)
        return;
    if (fn_710117b348(animation, CCharClassAttackTrack::refl_GetClass()) &&
        !fn_710117b348(target_animation, CCharClassMeleeTrack::refl_GetClass()))
        request->field_0x18 = true;
    UnkGobblerParams_l582cd8* const& params = self->params;
    if (!params)
        return;
    if (!fn_710117b348(animation, CCharClassGobblerApplyCustomImpulseTrack::refl_GetClass()))
        return;
    request->field_0xc8 = 1;
    request->impulse = Blend_l582cd8(target->x - self->owner->x,
                                     UnkImpulseKey_l582cd8(params->distance_max, params->impulse_far),
                                     UnkImpulseKey_l582cd8(params->distance_min, params->impulse_near));
}
