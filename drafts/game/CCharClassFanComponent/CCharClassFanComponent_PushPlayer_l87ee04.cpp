// CCharClassFanComponent's unit (tools/tu_map.py, unit 1336): the fan's push on the player. A player whose
// character class has the ignore-gale track gets none; otherwise the strength falls off along the fan's
// axis between its radii and points the way the axis does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassIgnoreGaleTrack.h"
#include "types.h"

using base::math::CVector3D;

// The player as this function reads it.
struct UnkFanPlayer_l87ee04 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1a8];
    void* field_0x210;
    u8 pad_0x218[0x8];
    UnkAnimationComponent* char_class;  // 0x220
};
static_assert(__builtin_offsetof(UnkFanPlayer_l87ee04, char_class) == 0x220, "");

struct UnkFanComponent_l87ee04 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0xa88];
    f32 outer_radius;  // 0xac0
    f32 inner_radius;  // 0xac4
    f32 max_distance;  // 0xac8
    u8 pad_0xacc[4];
    CVector3D axis;  // 0xad0
};
static_assert(__builtin_offsetof(UnkFanComponent_l87ee04, axis) == 0xad0, "");

struct UnkSoundProofTrigger_la2ffcc;
void fn_7100a47124(UnkSoundProofTrigger_la2ffcc* self);
void fn_7100f0e478(void* target, f32 strength);

static inline f32 Min1_l87ee04(f32 v) {
    return !(v >= 1.0f) ? v : 1.0f;
}

inline CVector3D Position_l87ee04(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline CVector3D Position_l87ee04(const UnkFanPlayer_l87ee04* player) {
    return CVector3D{player->x, player->y, player->z};
}

// The part of `v` that lies along `axis`.
inline CVector3D Along_l87ee04(const CVector3D& v, const CVector3D& axis) {
    return axis * (Dot(v, axis) / LengthSq(axis));
}

// Goes from `from` to `to` as `t` goes from 0 to 1.
inline f32 Ramp_l87ee04(f32 t, f32 from, f32 to) {
    f32 value = (1.0f - Min1_l87ee04(t)) * (from - to) + to;
    if (t <= 0.0f)
        value = from;
    return value;
}

// Goes from 1 to 0 as `t` goes from 0 to 1.
inline f32 Rest_l87ee04(f32 t) {
    f32 value = 1.0f - Min1_l87ee04(t);
    if (t <= 0.0f)
        value = 1.0f;
    return value;
}

inline s32 Sign_l87ee04(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_710087ee04(UnkFanComponent_l87ee04* self) {
    fn_7100a47124(reinterpret_cast<UnkSoundProofTrigger_la2ffcc*>(self));
    UnkFanPlayer_l87ee04* player = reinterpret_cast<UnkFanPlayer_l87ee04*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    if (player->char_class && fn_710117b348(player->char_class, CCharClassIgnoreGaleTrack::refl_GetClass())) {
        fn_7100f0e478(g_unk_7101d47310->field_0x38, 0.0f);
        return;
    }

    const CVector3D position = Position_l87ee04(player);
    const CVector3D centre = Position_l87ee04(self->owner);
    const f32 outer_radius = self->outer_radius;
    const f32 outer_sq = outer_radius * outer_radius;
    const CVector3D& axis = self->axis;
    const CVector3D diff = position - centre;
    const CVector3D along = axis * (Dot(diff, axis) / LengthSq(axis));
    const f32 max_sq = self->max_distance * self->max_distance;
    const f32 inner_sq = self->inner_radius * self->inner_radius;
    const f32 beyond = LengthSq(along) - inner_sq;
    const f32 width = outer_sq - inner_sq;
    const f32 near_speed = Ramp_l87ee04(LengthSq(along) / max_sq, 2100.0f, 1400.0f);
    const f32 base = player->field_0x210 ? 840.0f : 1400.0f;
    const f32 far = beyond / width;
    const f32 rest = Rest_l87ee04(far);
    const f32 far_speed = base * rest;
    const f32 speed = LengthSq(along) <= max_sq ? near_speed : far_speed;
    fn_7100f0e478(g_unk_7101d47310->field_0x38, speed * Sign_l87ee04(self->axis.x));
}
