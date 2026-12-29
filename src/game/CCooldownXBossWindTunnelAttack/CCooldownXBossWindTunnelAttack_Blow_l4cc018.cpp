// CCooldownXBossWindTunnelAttack's unit (tools/tu_map.py): each frame, sets the wind strength the player feels
// from the distance between the player and the boss along the tunnel, in bands that fade into each other over 100
// units.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassIgnoreGaleTrack.h"
#include "types.h"

void fn_7100f0e4dc(void* target, bool on);
void fn_7100f0e478(void* target, f32 strength);

// The distances between the bands, the last one the tunnel's length; all reached through the GOT.
extern f32 g_unk_7101a3ead8;
extern f32 g_unk_7101a3ead4;
extern f32 g_unk_7101a3ead0;
extern f32 g_unk_7101a3eacc;
extern f32 g_unk_7101a3eac8;

struct UnkSuit_l4cc018 {
    u8 pad_0x0[0x3a8];
    bool field_0x3a8;
};

struct UnkTarget_l4cc018 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x1f8 - 0x68];
    UnkSuit_l4cc018* field_0x1f8;
    u8 pad_0x200[0x10];
    void* field_0x210;
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkWindTunnel_l4cc018 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x60];
    s32 phase;  // 0x70
    u8 pad_0x74[0x4];
    bool stopped;  // 0x78
    u8 pad_0x79[0xb];
    bool timing;  // 0x84
    u8 pad_0x85[0x3];
    f32 time;  // 0x88
};

static inline base::math::CVector3D Add(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    base::math::CVector3D r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline base::math::CVector3D Sub(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    base::math::CVector3D r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline f32 Dot(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline base::math::CVector3D Scale(const base::math::CVector3D& a, f32 s) {
    base::math::CVector3D r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (v >= hi ? hi : v);
}

// Goes from `at_lo` to `at_hi` as `v` goes from `lo` to `hi`.
static inline f32 Fade(f32 v, f32 lo, f32 hi, f32 at_lo, f32 at_hi) {
    f32 t = Clamp((Clamp(v, lo, hi) - lo) / (hi - lo), 0.0f, 1.0f);
    return at_hi + (at_lo - at_hi) * (1.0f - t);
}

struct UnkWindTunnelAttack_l4cb680;

void fn_71004cc018(UnkWindTunnelAttack_l4cb680* attack, f32 dt) {
    UnkWindTunnel_l4cc018* self = reinterpret_cast<UnkWindTunnel_l4cc018*>(attack);
    fn_7100f0e4dc(g_unk_7101d47310->field_0x38, false);
    if (self->timing)
        self->time += dt;
    if (self->stopped)
        return;
    UnkTarget_l4cc018* target = reinterpret_cast<UnkTarget_l4cc018*>(fn_7100d7c990(self->owner));
    if (!target)
        return;

    f32 farthest_strength = 300.0f;
    f32 far_strength = 960.0f;
    f32 middle_strength = 1587.6001f;
    f32 near_strength = 1850.0f;
    if (!target->field_0x210 && target->field_0x1f8) {
        bool upgraded = target->field_0x1f8->field_0x3a8;
        near_strength = upgraded ? 1850.0f : 1460.0f;
        middle_strength = upgraded ? 1587.6001f : 1360.8f;
        far_strength = upgraded ? 960.0f : 576.0f;
        farthest_strength = upgraded ? 300.0f : 180.0f;
    }
    if (self->phase == 0) {
        near_strength = 3000.0f;
        middle_strength = 3000.0f;
    }

    bool ignoring = target->animation && fn_710117b348(target->animation, CCharClassIgnoreGaleTrack::refl_GetClass());
    bool held = target->animation && fn_710117ae38(target->animation, 0xc906c3bd30e0562f, false);

    UnkActor* owner = self->owner;
    base::math::CVector3D owner_pos = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    base::math::CVector3D offset = {g_unk_7101a3eac8 * 0.5f, 0.0f, 0.0f};
    base::math::CVector3D middle = Add(owner_pos, offset);
    base::math::CVector3D target_pos = {target->x, target->y, target->z};
    base::math::CVector3D delta = Sub(target_pos, middle);
    base::math::CVector3D axis = {-1.0f, 0.0f, 0.0f};
    base::math::CVector3D along = Scale(axis, Dot(delta, axis));
    f32 distance = __builtin_sqrtf(Dot(along, along));

    f32 strength = middle_strength;
    if (ignoring) {
        strength = 0.0f;
        if (held)
            fn_7100f0e4dc(g_unk_7101d47310->field_0x38, true);
    } else if (distance <= g_unk_7101a3ead8) {
        strength = 3000.0f;
    } else if (distance <= g_unk_7101a3ead0) {
        if (distance <= g_unk_7101a3ead8 + 100.0f)
            strength = Fade(distance - g_unk_7101a3ead8, 0.0f, 100.0f, 3000.0f, near_strength);
        else
            strength = Fade(distance, g_unk_7101a3ead4, g_unk_7101a3ead0, near_strength, middle_strength);
    } else if (!fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310))) {
        if (distance <= g_unk_7101a3ead0 + 100.0f)
            strength = Fade(distance - g_unk_7101a3ead0, 0.0f, 100.0f, middle_strength, far_strength);
        else
            strength = Fade(distance, g_unk_7101a3eacc, g_unk_7101a3eac8, far_strength, farthest_strength);
    }
    fn_7100f0e478(g_unk_7101d47310->field_0x38, -strength);
}
