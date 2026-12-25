// CKraidSpinningNailsAttack's unit (tools/tu_map.py unit 918): throws the current nail from the launch point of
// the entry's kind, aimed along its angle, with the speed and gravity whose arc reaches the target, and plays
// the kind's throw on Kraid's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CKraidAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkActorPosition.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkActorDefFactory;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeType_b52;
struct UnkEntity;

// The nail's actor definition.
extern CStrId g_unk_71726f3180 __attribute__((visibility("hidden")));
// The distances the speed is interpolated between in Kraid's first phase.
extern f32 g_unk_7101a540f8;
extern f32 g_unk_7101a540fc;

struct UnkRefl_fn_71005f6f7c;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71005f6f7c>(void*);

struct UnkKraidName_l5f6a60 {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkKraidDefType_l5f6a60 {
    u32 id;
};

struct UnkKraidAI_l5f6a60 : ReflectedObject {
    u8 pad_0x8[0x1140 - 0x8];
    s32 phase;  // 0x1140
};

// One throw: the hand (1 to 4) and the angle.
struct UnkKraidNailEntry_l5f6a60 {
    u8 pad_0x0[0x8];
    s32 kind;  // 0x8
    u8 pad_0xc[0x4];
    f32 angle;  // 0x10, degrees
};

// The nail's character class: the speeds of a throw by kind.
struct UnkKraidNailClass_l5f6a60 : ReflectedObject {
    u8 pad_0x8[0x138 - 0x8];
    f32 near_speed_odd;   // 0x138
    f32 far_speed_odd;    // 0x13c
    f32 near_speed_even;  // 0x140
    f32 far_speed_even;   // 0x144
    f32 speed_odd;        // 0x148
    f32 speed_even;       // 0x14c
};

struct UnkKraidNailMovement_l5f6a60 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkKraidNailClass_l5f6a60* nail_class;  // 0x10
    u8 pad_0x18[0x40 - 0x18];
    base::math::Vector3 direction;  // 0x40
    u8 pad_0x4c[0x108 - 0x4c];
    f32 gravity;  // 0x108
    u8 pad_0x10c[0x5d4 - 0x10c];
    f32 speed;  // 0x5d4
};
static_assert(__builtin_offsetof(UnkKraidNailMovement_l5f6a60, speed) == 0x5d4, "layout");

struct UnkProjectileMovement3_b46a3;
struct UnkWeakTarget;
struct UnkProjectileMovement;
void fn_7100ac397c(UnkProjectileMovement3_b46a3* self, UnkWeakTarget* target);
void fn_7100ac64cc(UnkProjectileMovement* self);

struct UnkKraidAI_l5f7058;

struct UnkKraidNailsAttack_l5f6a60 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    UnkKraidNailEntry_l5f6a60* entry;  // 0x58
};

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return from + t * (to - from);
}

// By the throw's kind (1 to 4): the animation track, the launch point on the model and the action.
static inline bool ThrowIds(s32 kind, u64& track, u64& point, u64& action) {
    switch (kind) {
    case 1:
        track = 0xdda81a3d3b5e584;
        point = 0x3f6f3277caa4b578;
        action = 0x838b49efd9708402;
        break;
    case 2:
        track = 0x306a299dd82f1859;
        point = 0xed34fcacc6f2bbba;
        action = 0x9b226167fa0ddd95;
        break;
    case 3:
        track = 0x4a70fb4a78521ab0;
        point = 0x78c5489e61434a4c;
        action = 0x838b49efd9708402;
        break;
    case 4:
        track = 0x77c0537473c8e76d;
        point = 0xaa9e86456d15448e;
        action = 0x9b226167fa0ddd95;
        break;
    default:
        return false;
    }
    return true;
}

void fn_71005f6a60(UnkKraidNailsAttack_l5f6a60* self) {
    u64 launch_point = ~0ull;
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    UnkKraidAI_l5f6a60* kraid = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74())
                                    ? static_cast<UnkKraidAI_l5f6a60*>(ai)
                                    : nullptr;

    u64 action;
    u64 track;
    u64 point;
    if (ThrowIds(self->entry->kind, track, point, action))
        launch_point = point;
    else
        action = track = ~0ull;

    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkKraidName_l5f6a60* name = reinterpret_cast<UnkKraidName_l5f6a60*>(g_unk_71726f3180.data);
    ++name->use_count;
    const char* text = name->text;
    UnkKraidDefType_l5f6a60 type;
    type.id = g_unk_7172a0ba48;
    UnkActor* nail = reinterpret_cast<UnkActor*>(fn_710119438c(
        factory, text, &g_unk_71726f3180, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    if (!nail)
        return;

    UnkActor* owner = self->owner;
    base::math::Vector3 position(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    base::math::Matrix44 node = {};
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(owner->field_0x228), &launch_point, &node, 0))
        position = base::math::Vector3(node.m[3], node.m[7], node.m[11]);

    f32 angle = self->entry->angle * 3.141592653589793 / 180.0;
    base::math::Vector3 direction = RotateVec3AboutZ(base::math::Vector3(1.0f, 0.0f, 0.0f), angle);
    if (fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2] < 0.0f)
        direction.x = -direction.x;
    f32 length = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    f32 inverse = 1.0f / (length + 0.0001f);
    direction.x = direction.x * inverse;
    direction.y = inverse * direction.y;
    direction.z = inverse * direction.z;

    nail->vf_0xd0(&position, true);
    UnkKraidNailMovement_l5f6a60* movement = reinterpret_cast<UnkKraidNailMovement_l5f6a60*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71005f6f7c>(nail));
    if (!movement)
        return;
    UnkKraidNailClass_l5f6a60* nail_class = movement->nail_class;
    if (!nail_class || !fn_710009d50c(nail_class->refl_GetDynamicClass(), fn_7100602d44()))
        return;

    movement->direction = direction;
    fn_7100ac397c(reinterpret_cast<UnkProjectileMovement3_b46a3*>(movement),
                  reinterpret_cast<UnkWeakTarget*>(self->owner));
    UnkActorPosition target = fn_7100d7b7a8(fn_7100d7c990(self->owner));
    if (kraid && kraid->phase == 1) {
        // In the second phase, a point just ahead of Kraid's own.
        base::math::Vector3 point = fn_71005fd8c0(reinterpret_cast<UnkKraidAI_l5f7058*>(kraid));
        target.y = point.y;
        target.z = point.z;
        target.x = point.x + 100.0f;
    } else if (self->entry->kind == 2 || self->entry->kind == 4) {
        target.y += 150.0f;
    }
    f32 target_x = target.x;
    f32 dy = target.y - position.y;
    f32 dx = target_x - position.x;
    f32 distance = fabsf(target_x - position.x);

    f32 speed;
    if (!kraid || kraid->phase != 0) {
        if (self->entry->kind == 1 || self->entry->kind == 3)
            speed = nail_class->speed_odd;
        else
            speed = nail_class->speed_even;
    } else {
        f32 t = distance / (g_unk_7101a540fc - g_unk_7101a540f8);
        if (self->entry->kind == 1 || self->entry->kind == 3)
            speed = Lerp(nail_class->near_speed_odd, nail_class->far_speed_odd, t);
        else
            speed = Lerp(nail_class->near_speed_even, nail_class->far_speed_even, t);
    }

    // The gravity of a parabola that leaves at `angle` with `speed` and passes through the target.
    dy -= distance * tanf(angle);
    f32 c = cosf(angle);
    movement->speed = speed;
    movement->gravity = dy * (c * (speed * (speed * -2.0f) * c)) / (dx * dx);
    fn_7100ac64cc(reinterpret_cast<UnkProjectileMovement*>(movement));

    UnkSendAction(self->owner->field_0x220, action, track, 2, base::global::timeline::AllLayers().bits);
}
