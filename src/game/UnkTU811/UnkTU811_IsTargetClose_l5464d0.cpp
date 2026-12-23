// Unit 811 (CEmmyAIComponent): whether the target counts as close to the EMMI, from a measured distance
// or, without one, from the target's place relative to the actor's facing. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkEmmyTargetFlags {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkEmmyPoint {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkEmmyAI_l5464d0 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x14ba8 - 0x38];
    UnkEmmyPoint field_0x14ba8;
};

struct UnkEmmyLabAI_A2_b70;  // the same component, as CEmmyLabAIComponent_SetActive_l4f7570.cpp spells it
bool fn_7100546738(UnkEmmyLabAI_A2_b70* self, f32* distance, bool flag);

// Whether two actors face opposite ways.
inline bool IsFacing(UnkActor* target, UnkActor* const& actor) {
    const base::math::Matrix44& tm = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(target->field_0x38));
    f32 tx = tm.m[2];
    f32 ty = tm.m[6];
    f32 tz = tm.m[10];
    const base::math::Matrix44& am = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    f32 ax = am.m[2];
    f32 ay = am.m[6];
    f32 az = am.m[10];
    return tx * ax + ty * ay + tz * az < 0.0f;
}

static bool IsCloseByFacing(UnkEmmyAI_l5464d0* self) {
    const UnkEmmyPoint& point = self->field_0x14ba8;
    UnkActor* target = fn_7100d7c990(self->actor);
    UnkActorPosition pos = fn_7100d7b7a8(self->actor);
    f32 dx = point.x - pos.x;
    f32 dy = point.y - pos.y;
    f32 dz = point.z - pos.z;

    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
    f32 fx = m.m[2];
    f32 fy = m.m[6];
    f32 fz = m.m[10];
    if (dx * fx + dy * fy + dz * fz < 0.0f)
        return true;
    if (dx * dx + dy * dy + dz * dz < 40000.0f)
        return true;

    return static_cast<UnkEmmyTargetFlags*>(target->field_0x1f0)->field_0xf9 && IsFacing(target, self->actor) &&
           __builtin_fabsf(dx) <= 200.0f;
}

bool fn_71005464d0(UnkEmmyAI_l5464d0* self) {
    f32 dist = -1.0f;
    fn_7100546738(reinterpret_cast<UnkEmmyLabAI_A2_b70*>(self), &dist, false);
    bool close = dist < 100.0f;
    if (dist == -1.0f)
        close = IsCloseByFacing(self);
    return close;
}
