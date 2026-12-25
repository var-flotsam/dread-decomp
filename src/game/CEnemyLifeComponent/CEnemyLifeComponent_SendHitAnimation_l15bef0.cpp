// CEnemyLifeComponent's unit: sends the owner's animation the hit's own animation when it names one, else the
// "hit from behind" one when the attacker stands behind the owner, else the plain hit one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

struct UnkLifeActor_l15bef0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    void* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkLifeActor_l15bef0, animation) == 0x220, "UnkLifeActor_l15bef0 layout");

struct UnkHitSource_l15bef0 {
    u8 pad_0x0[0x10];
    UnkLifeActor_l15bef0* actor;  // 0x10
};

struct UnkHit_l15bef0 {
    u8 pad_0x0[0x8];
    UnkHitSource_l15bef0* source;  // 0x8
    u8 pad_0x10[0x16];
    u8 mode;  // 0x26
    u8 pad_0x27[0x79];
    CStrId animation;  // 0xa0
};

struct UnkLifeTunables_l15bef0 {
    u8 pad_0x0[0x60];
    CStrId hit_animation;         // 0x60
    CStrId hit_behind_animation;  // 0x68
};

struct UnkEnemyLife_l15bef0 {
    u8 pad_0x0[0x30];
    UnkLifeActor_l15bef0* actor;  // 0x30
    u8 pad_0x38[0x260 - 0x38];
    UnkLifeTunables_l15bef0* tunables;  // 0x260
};

// Not static: a static one would be handed the pointer, which turns its comparison round.
inline bool IsEmpty_l15bef0(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

// The animation track the hit actions play on.
static const u64 kHitTrack = 0xf4061ff25a2163d6;

void fn_710115bef0(UnkEnemyLife_l15bef0* self, UnkHit_l15bef0* hit) {
    UnkLifeActor_l15bef0* actor = self->actor;
    void* animation = actor->animation;
    if (!animation)
        return;
    const u32 mode = hit->mode << 3;

    if (!IsEmpty_l15bef0(hit->animation)) {
        UnkSendAction(animation, hit->animation.data->Key(), kHitTrack, mode,
                      base::global::timeline::AllLayers().bits);
        return;
    }

    UnkLifeActor_l15bef0* attacker = hit->source ? hit->source->actor : nullptr;
    if (actor && attacker) {
        f32 attacker_x = attacker->xform.m[0][3];
        f32 x = actor->xform.m[0][3];
        base::math::Vector3 angle = actor->xform.GetAngle();
        const CStrId& behind = self->tunables->hit_behind_animation;
        if (!IsEmpty_l15bef0(behind)) {
            f32 dx = attacker_x - x;
            f32 facing = angle.y > 0.0f ? 1.0f : -1.0f;
            bool facing_right = facing > 0.0f;
            bool facing_left = facing < 0.0f;
            bool from_left = dx < 0.0f;
            bool from_right = dx > 0.0f;
            if ((from_left & facing_right) | (from_right & facing_left)) {
                UnkSendAction(self->actor->animation, behind.data->Key(), kHitTrack, mode,
                              base::global::timeline::AllLayers().bits);
                return;
            }
        }
    }

    if (!IsEmpty_l15bef0(self->tunables->hit_animation))
        UnkSendAction(self->actor->animation, self->tunables->hit_animation.data->Key(), kHitTrack, mode,
                      base::global::timeline::AllLayers().bits);
}
