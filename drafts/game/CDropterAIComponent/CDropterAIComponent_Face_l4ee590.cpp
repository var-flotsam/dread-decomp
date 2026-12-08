// CDropterAIComponent unit: fn_71004ee590 sends the owner's animation a cleared kind-5 block, turns
// the owner to the movement's up vector and pitches it up or down by the side its target is on.
// Names and layouts are placeholders.
#include <math.h>

#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkEnemyMovement_A5;

struct UnkDropterOwner_l4ee590 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkEnemyMovement_A5* movement;  // 0x218
    u8 pad_0x220[0x298 - 0x220];
    void* animation;  // 0x298

    // The transform's angles with x replaced, wrapped to [-pi, pi].
    base::math::Vector3 AnglesWithYaw(f32 yaw) {
        base::math::Vector3 in(yaw, xform.GetAngle().y, 0.0f);
        return WrapAngles3ToPi(&in);
    }

    void vf_0xd8(const base::math::Vector3* angles, bool force) {
        reinterpret_cast<void (*)(UnkDropterOwner_l4ee590*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(
            this, angles, force);
    }
};
static_assert(__builtin_offsetof(UnkDropterOwner_l4ee590, animation) == 0x298, "layout");

struct UnkDropterAI_l4ee590 {
    u8 pad_0x0[0x30];
    UnkDropterOwner_l4ee590* owner;  // 0x30
};

void fn_71004ee590(UnkDropterAI_l4ee590* self) {
    UnkDropterOwner_l4ee590* owner = self->owner;
    UnkEnemyMovement_A5* movement = owner->movement;
    if (!movement)
        return;

    UnkParams params;
    __builtin_memset(params.field_0x8, 0, 13);
    __builtin_memset(params.field_0x20, 0, 16);
    params.field_0x30 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x34 = 5;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x18 = 0;
    params.field_0x1c = 1;
    fn_71006f4b0c(owner->animation, &params, 1);

    base::math::Vector3 up = fn_71010c9ad0(movement);
    f32 yaw = -(atan2f(-up.y, -up.x) + 1.5707964f);
    base::math::Vector3 angles = self->owner->AnglesWithYaw(yaw);

    UnkActor* actor = reinterpret_cast<UnkActor*>(self->owner);
    f32 ox = actor->field_0x44, oy = actor->field_0x54, oz = actor->field_0x64;
    UnkActor* target = fn_7100d7c990(actor);
    f32 dx = ox - target->field_0x44;
    f32 dy = oy - target->field_0x54;
    f32 dz = oz - target->field_0x64;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    angles.y = dx * inv < 0.0f ? 1.5707964f : -1.5707964f;
    self->owner->vf_0xd8(&angles, true);
}
