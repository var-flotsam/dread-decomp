// CDropterAIComponent unit: fn_71004ee590 sends the owner's animation a cleared kind-5 block, turns
// the owner to the movement's up vector and pitches it up or down by the side its target is on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CDropterAIComponent.h"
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

    void vf_0xd8(const base::math::Vector3* angles, bool force) {
        reinterpret_cast<void (*)(UnkDropterOwner_l4ee590*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(
            this, angles, force);
    }
};

struct UnkDropterAI_l4ee590 {
    u8 pad_0x0[0x30];
    UnkDropterOwner_l4ee590* owner;  // 0x30
};

static inline UnkActor* Actor(UnkDropterOwner_l4ee590* owner) {
    return reinterpret_cast<UnkActor*>(owner);
}

static inline base::math::Vector3 Wrapped(const base::math::Vector3& angles) {
    return WrapAngles3ToPi(&angles);
}

// CLEANUP(steering): fixed-store: the parameter block's two byte ranges cleared whole, their members not known
void fn_71004ee590(UnkDropterHit_b58* component) {
    UnkDropterAI_l4ee590* self = reinterpret_cast<UnkDropterAI_l4ee590*>(component);
    UnkActor* actor = Actor(self->owner);
    UnkEnemyMovement_A5* movement = static_cast<UnkEnemyMovement_A5*>(actor->field_0x218);
    if (!movement)
        return;

    void* animation = actor->field_0x298;
    UnkParams params;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    params.field_0x18 = 0;
    params.field_0x1c = 1;
    fn_71006f4b0c(animation, &params, 1);

    base::math::Vector3 up = fn_71010c9ad0(movement);
    f32 yaw = -(atan2f(-up.y, -up.x) + 1.5707964f);
    base::math::Vector3 angles = Wrapped(base::math::Vector3(yaw, self->owner->xform.GetAngle().y, 0.0f));

    UnkActor* own = Actor(self->owner);
    f32 x = own->field_0x44;
    f32 y = own->field_0x54;
    f32 z = own->field_0x64;
    UnkActor* target = fn_7100d7c990(own);
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 tz = target->field_0x64;
    f32 dx = x - tx;
    f32 dy = y - ty;
    f32 dz = z - tz;
    f32 side = dx * (1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f));
    angles.y = side < 0.0f ? 1.5707964f : -1.5707964f;
    self->owner->vf_0xd8(&angles, true);
}
