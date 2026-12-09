// CQuetzoaEnergyWaveMovementComponent's unit (tools/tu_map.py): launches the wave once (state +0x5ec
// from 0 to 1): orients the owner's object along the given direction, sets an id on the owner's
// timeline, and aims 20 units above the given position. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

void fn_71007d2ce0(char* self, const base::math::Matrix44& m);
void fn_71007d2d64(char* self);

inline base::math::Vector3 Cross(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.z * b.y - a.y * b.z, a.x * b.z - a.z * b.x, a.y * b.x - a.x * b.y);
}

// The matrix with the given axes as its columns and the given origin.
inline base::math::Matrix44 Basis(const base::math::Vector3& x, const base::math::Vector3& y,
                                  const base::math::Vector3& z, const base::math::Vector3* origin) {
    base::math::Matrix44 m;
    fn_71000769f0(&m, &x, &y, &z, origin);
    return m;
}

struct UnkEnergyWaveLaunchKey_l64cc30;
extern UnkEnergyWaveLaunchKey_l64cc30 g_unk_710164a3d0;  // reached through the GOT

struct UnkEnergyWaveLaunch_l64cc30 {
    u8 pad_0x0[0x14];
    base::math::Vector3 pos;
    u8 pad_0x20[0x2c - 0x20];
    base::math::Vector3 dir;
};

struct UnkEnergyWave_l64cc30 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x4b8 - 0x38];
    u64 field_0x4b8;
    u32 field_0x4c0;
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    base::math::Vector3 target;
    u32 field_0x5e4;
    u8 pad_0x5e8[4];
    u32 state;
};

void fn_710064cc30(UnkEnergyWave_l64cc30* self, void* sender, const UnkEnergyWaveLaunch_l64cc30* launch) {
    if (self->state != 0)
        return;
    self->field_0x5e4 = 0;
    self->state = 1;
    if (char* obj = fn_71003be154(self->owner)) {
        base::math::Vector3 dir = launch->dir;
        const base::math::Vector3* origin = &launch->pos;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        base::math::Vector3 axis;
        axis = base::math::Vector3(m.m[0], m.m[4], m.m[8]);
        base::math::Vector3 side = Cross(dir, axis);
        fn_71007d2ce0(obj, Basis(axis, dir, side, origin));
        fn_71007d2d64(obj);
    }
    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a3d0), &mask.id, false, -1.0f);
    }
    self->field_0x4b8 = 0;
    self->field_0x4c0 = 0;
    const base::math::Vector3& pos = launch->pos;
    base::math::Vector3 target = {pos.x + 0.0f, pos.y + 20.0f, pos.z + 0.0f};
    self->target = target;
}
