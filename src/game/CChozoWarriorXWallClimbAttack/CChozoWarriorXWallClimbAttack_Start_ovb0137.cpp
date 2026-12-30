// CChozoWarriorXWallClimbAttack's unit (tools/tu_map.py): the attack's start, with a new trail effect (as src/game/CChozoWarriorXSpitMovementComponent/CChozoWarriorXSpitMovementComponent_Launch_ovb0127.cpp creates one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/UnkParams_7101a2e208.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU252.h"
#include "game/UnkTrailColor_ovb0137.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkAttackBase;
struct UnkEffectSink;

struct UnkWallClimbAttack_ovb0137 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x38];
    UnkSceneObject* trail;  // 0x48
};

// The attack's start: after the base start, a kind-3 parameter block for the owner's effect sink and
// the AI's pick for the negated facing x (as fn_71004954d4), then a new trail effect at +0x48.
void fn_710048cbe8(UnkWallClimbAttack_ovb0137* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (ai) {
        UnkEffectSink* sink = static_cast<UnkEffectSink*>(self->owner->field_0x218);
        if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_710048db44()) && sink) {
            UnkParams_7101a2e208 params;
            params.field_0x8.has = false;
            params.field_0x10.has = false;
            params.field_0x18.value = {0.0f, 0.0f, 0.0f};
            params.field_0x18.has = false;
            params.field_0x28.value = {0.0f, 0.0f, 0.0f};
            params.field_0x28.has = false;
            params.vtable = g_unk_7101a2e208 + 2;
            params.field_0x3d = false;
            params.field_0x38 = 3;
            fn_71010c7e6c(sink, &params, 1);
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
            fn_710049c2f4(ai, -m.m[2]);
        }
    }
    UnkRenderManager* manager = g_unk_7101d47300;
    UnkSceneObject* trail = nullptr;
    fn_7100149930(manager->field_0x218, nullptr, &trail, &base::global::CStrId::Empty());
    fn_7100219ae0(manager, trail ? &trail->field_0x8 : nullptr, 0);
    self->trail = trail;
    fn_7100148190(trail, 6, UnkTrailColor_ovb0137(1.0f, 0.0f, 0.0f, 1.0f), true, 425.0f, 50.0f, 1.0f);
    fn_71001beee4(self->trail->field_0x130, 1);
    fn_7100149490(self->trail, false);
}
