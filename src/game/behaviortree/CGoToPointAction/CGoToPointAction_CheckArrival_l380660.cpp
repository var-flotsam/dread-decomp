// behaviortree::CGoToPointAction's unit: notes whether the owner is within the action's radius of its target
// point (in the plane while its movement is in mode 1), then stops the navigation and, when the settings ask for
// it, the enemy movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CEnemyMovement.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The movement at the owner's +0x218: its position in the plane.
struct UnkPlaneMovement_l380660 {
    u8 pad_0x0[0x974];
    CVector2D position;  // 0x974
};

// The action's settings.
struct UnkGoToPointSettings_l380660 {
    f32 radius;
    bool stop_movement;  // 0x4
};

struct UnkGoToPointAction_l380660 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x1c];
    CVector3D target;  // 0x3c
    bool reached;      // 0x48
    u8 pad_0x49[0x12aec - 0x49];
    UnkGoToPointSettings_l380660 settings;  // 0x12aec
};
static_assert(__builtin_offsetof(UnkGoToPointAction_l380660, settings) == 0x12aec, "layout");

// The kind-5 parameter block (game_s2/UnkParams.h) with the byte at +0x3a named.
struct UnkParams5_l380660 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

static inline bool IsNearInPlane(const UnkGoToPointAction_l380660* self, const UnkPlaneMovement_l380660* movement) {
    CVector2D point;
    fn_710007b430(&point, &self->target);
    f32 dx = point.x - movement->position.x;
    f32 dy = point.y - movement->position.y;
    return dx * dx + dy * dy <= self->settings.radius * self->settings.radius;
}

static inline bool IsNearInSpace(const UnkGoToPointAction_l380660* self) {
    const UnkActor* owner = self->owner;
    return DistanceSq(self->target, CVector3D{owner->field_0x44, owner->field_0x54, owner->field_0x64}) <=
           self->settings.radius * self->settings.radius;
}

// CLEANUP(steering): fixed-store: runs of the effect block's members are zeroed in one block each
void fn_7100380660(UnkGoToPointAction_l380660* self) {
    auto* movement = static_cast<UnkPlaneMovement_l380660*>(self->owner->field_0x218);
    if (!(fn_71010cc3a4(movement) == 1 ? IsNearInPlane(self, movement) : IsNearInSpace(self)))
        self->reached = false;
    else
        self->reached = true;

    UnkActor* owner = self->owner;
    if (!owner || !owner->field_0x240)
        return;
    UnkNavigation* navigation = fn_71010fccf8(static_cast<UnkAIComponent*>(owner->field_0x240));
    if (!navigation)
        return;

    UnkParams5_l380660 params;
    params.field_0x1c = 0;
    params.field_0x20 = nullptr;
    params.field_0x28 = nullptr;
    params.field_0x8 = {};
    params.field_0x14 = 0;
    params.field_0x30 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    params.kind = 5;
    params.field_0x3a = self->settings.stop_movement;
    params.field_0x3b = 1;
    fn_71006f4b0c(navigation, &params, self->settings.stop_movement);

    auto* enemy = static_cast<ReflectedObject*>(self->owner->field_0x1f0);
    if (!enemy || !fn_710009d50c(enemy->refl_GetDynamicClass(), CEnemyMovement::refl_GetClass()))
        return;
    if (fn_71010cc3a4(enemy) != 1 || !self->settings.stop_movement)
        return;

    UnkEffectParams_b0117 effect;
    effect.field_0xc = 0;
    effect.field_0x14 = 0;
    __builtin_memset(effect.field_0x18, 0, 13);
    __builtin_memset(effect.field_0x28, 0, 13);
    effect.vtable = g_unk_7101a24db8 + 2;
    effect.field_0x3d = 0;
    effect.field_0x3f = 0;
    effect.field_0x41 = 0;
    effect.field_0x52 = 0;
    __builtin_memset(effect.field_0x44, 0, 13);
    effect.field_0x38 = 1;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(enemy), &effect, 1);
}
