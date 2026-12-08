// CGoToPointAction (tools/tu_map.py unit 476): checks whether the owner has come within the action's
// radius of the target point (in the plane for movements in mode 1), then hands the navigation and the
// enemy movement their parameter blocks. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAIComponent.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CEnemyMovement.h"
#include "types.h"

// The movement at the owner's +0x218: its position in the plane.
struct UnkPlaneMovement_l380660 {
    u8 pad_0x0[0x974];
    f32 x;  // 0x974
    f32 y;  // 0x978
};

// The action's settings.
struct UnkGoToPointSettings_l380660 {
    f32 radius;
    bool flag;  // 0x4
};

struct UnkGoToPointAction_l380660 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x1c];
    base::math::CVector3D target;  // 0x3c
    bool reached;  // 0x48
    u8 pad_0x49[0x12aec - 0x49];
    UnkGoToPointSettings_l380660 settings;  // 0x12aec
};
static_assert(__builtin_offsetof(UnkGoToPointAction_l380660, settings) == 0x12aec, "layout");

// The kind-5 parameter block with the byte at +0x3a named.
struct UnkParams5_l380660 {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[3];
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// Whether the owner is within the radius of the target point: in the plane when its movement is in
// mode 1, in space otherwise.
inline bool IsWithinRadius_l380660(UnkGoToPointAction_l380660* self, UnkGoToPointSettings_l380660* settings) {
    void* movement = self->owner->field_0x218;
    if (fn_71010cc3a4(movement) == 1) {
        base::math::CVector2D point;
        fn_710007b430(&point, &self->target);
        UnkPlaneMovement_l380660* plane = static_cast<UnkPlaneMovement_l380660*>(movement);
        f32 dx = point.x - plane->x;
        f32 dy = point.y - plane->y;
        return dx * dx + dy * dy <= settings->radius * settings->radius;
    }
    UnkActor* owner = self->owner;
    f32 dx = self->target.x - owner->field_0x44;
    f32 dy = self->target.y - owner->field_0x54;
    f32 dz = self->target.z - owner->field_0x64;
    return dx * dx + dy * dy + dz * dz <= settings->radius * settings->radius;
}

void fn_7100380660(UnkGoToPointAction_l380660* self) {
    UnkGoToPointSettings_l380660* settings = &self->settings;
    if (IsWithinRadius_l380660(self, settings))
        self->reached = true;
    else
        self->reached = false;

    UnkActor* owner = self->owner;
    if (!owner || !owner->field_0x240)
        return;
    UnkNavigation* navigation = fn_71010fccf8(static_cast<UnkAIComponent*>(owner->field_0x240));
    if (!navigation)
        return;

    UnkParams5_l380660 params;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    params.vtable = g_unk_7101a25b10 + 2;
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    params.field_0x39 = 0;
    params.field_0x3d = 0;
    params.field_0x34 = 5;
    bool flag = settings->flag;
    params.field_0x3b = 1;
    params.field_0x3a = flag;
    fn_71006f4b0c(navigation, &params, flag);

    auto* enemy = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x1f0);
    if (!enemy)
        return;
    if (!fn_710009d50c(enemy->refl_GetDynamicClass(), CEnemyMovement::refl_GetClass()))
        return;
    if (fn_71010cc3a4(enemy) != 1 || !settings->flag)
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
