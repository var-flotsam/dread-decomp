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

static inline f32 Clamp_l87ee04(f32 v, f32 lo, f32 hi) {
    if (v <= lo)
        return lo;
    if (v >= hi)
        return hi;
    return v;
}

// Goes from `at_lo` to `at_hi` as `v` goes from `lo` to `hi`.
static inline f32 Fade_l87ee04(f32 v, f32 lo, f32 hi, f32 at_lo, f32 at_hi) {
    f32 t = Clamp_l87ee04((v - lo) / (hi - lo), 0.0f, 1.0f);
    return (1.0f - t) * (at_lo - at_hi) + at_hi;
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

    const CVector3D position = {player->x, player->y, player->z};
    const CVector3D centre = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
    const CVector3D& axis = self->axis;
    const CVector3D diff = position - centre;
    const CVector3D along = axis * (Dot(diff, axis) / LengthSq(axis));
    const f32 outer = self->outer_radius;
    const f32 outer_sq = outer * outer;
    const f32 inner = self->inner_radius;
    const f32 inner_sq = inner * inner;
    const f32 max = self->max_distance;
    const f32 max_sq = max * max;
    const f32 along_sq = LengthSq(along);
    const f32 beyond = along_sq - inner_sq;
    const f32 far = Clamp_l87ee04(beyond / (outer_sq - inner_sq), 0.0f, 1.0f);
    const f32 near_speed = Fade_l87ee04(along_sq, 0.0f, max_sq, 2100.0f, 1400.0f);
    const f32 base = player->field_0x210 ? 840.0f : 1400.0f;
    const f32 far_speed = base * (1.0f - far);
    const f32 speed = along_sq <= max_sq ? near_speed : far_speed;
    fn_7100f0e478(g_unk_7101d47310->field_0x38, speed * Sign_l87ee04(self->axis.x));
}
