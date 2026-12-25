// CQuetzoaEnergyWaveMovementComponent's unit (tools/tu_map.py): launches the wave once (state +0x5ec
// from 0 to 1): orients the owner's object along the given direction, sets an id on the owner's
// timeline, and aims 20 units above the given position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkVec3fOps.h"
#include "types.h"
#include "UnkLeftoverReg.h"

void fn_71007d2ce0(char* self, base::math::Matrix44 m);
void fn_71007d2d64(char* self);

// The x axis of a transform: the first column of its matrix.
inline base::math::Vector3 AxisX(const base::math::Matrix44& m) {
    f32 x = m.m[0];
    f32 y = m.m[4];
    f32 z = m.m[8];
    base::math::Vector3 axis;
    f32* elements = &axis.x;
    elements[0] = x;
    elements[1] = y;
    elements[2] = z;
    return axis;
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

// The names the unit's hit handler (fn_710064cb94) declares the parameters with.
struct UnkEnergyWave_b65a4;
struct UnkEnergyWaveHit_b65a4;

// The second argument is unused (the original leaves x1 as it is).
struct UnkUnused_b65a4 : UnkLeftoverReg {};

void fn_710064cc30(UnkEnergyWave_b65a4* wave, UnkUnused_b65a4, const UnkEnergyWaveHit_b65a4* hit) {
    auto* self = reinterpret_cast<UnkEnergyWave_l64cc30*>(wave);
    auto* launch = reinterpret_cast<const UnkEnergyWaveLaunch_l64cc30*>(hit);
    if (self->state != 0)
        return;
    self->field_0x5e4 = 0;
    self->state = 1;
    if (char* obj = fn_71003be154(self->owner)) {
        base::math::Vector3 dir = launch->dir;
        const base::math::Vector3* origin = &launch->pos;
        base::math::Vector3 axis =
            AxisX(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)));
        base::math::Vector3 side = Cross(axis, dir);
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
