// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): the node's run. While the dash
// track plays, steps the dash by its phase (+0x6c); before the dash has started, tries to start it and
// otherwise gives up the attack order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAttackComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkParams_7101a24b80.h"
#include "game/behaviortree/CAttackAction.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

#include <math.h>

struct UnkEffectSink;

struct UnkHyperDashAttackAction_l449e48 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x69 - 0x20];
    bool started;  // 0x69
    u8 pad_0x6a[2];
    s32 phase;  // 0x6c
    bool field_0x70;
    u8 pad_0x71[3];
    f32 target_x;  // 0x74
    u8 pad_0x78[8];
    s32 direction;  // 0x80
};

void fn_710044a010(UnkHyperDashAttackAction_l449e48* self);
void fn_710044ae1c(UnkHyperDashAttackAction_l449e48* self);

u32 fn_7100449e48(UnkHyperDashAttackAction_l449e48* self) {
    if (!self->started &&
        fn_710117b348(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), fn_7100c25518())) {
        switch (self->phase) {
        case 1:
        case 2:
        case 3:
            fn_710044a010(self);
            return 2;
        case 0:
            break;
        default:
            return 2;
        }
        UnkActor* actor = self->actor;
        f32 x = actor->field_0x44;
        f32 delta = self->target_x - x;
        s32 side = (delta > 0.0f) - (delta < 0.0f);
        if ((f32)side != (f32)self->direction)
            delta = 0.0f;
        if (UnkEffectSink* sink = static_cast<UnkEffectSink*>(actor->field_0x218)) {
            UnkParams_7101a24b80 params;
            params.vtable = g_unk_7101a24b80 + 2;
            params.field_0x8.has = false;
            params.kind = 0;
            params.field_0x18.value = {};
            params.field_0x18.has = false;
            params.field_0x28.value = {};
            params.field_0x28.has = false;
            params.field_0x10.value = fabsf(delta);
            params.field_0x10.has = true;
            fn_71010c7e6c(sink, &params, 0);
        }
        if (fabsf(delta) < 10.0f)
            fn_710044ae1c(self);
        return 2;
    }
    if (!self->started) {
        void* target = CHyperDashAttackAction_GetNamedOrCurrentAttack(reinterpret_cast<UnkHyperDashNode_ovb0095*>(self));
        self->started = fn_7100449bdc(reinterpret_cast<UnkHyperDashAttackAction_l4496a8*>(self), target,
                                      self->field_0x70);
        if (self->started)
            return 2;
        char* instance = g_unk_71726b2398;
        if (!instance) {
            instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
            fn_71011a664c(instance);
            g_unk_71726b2398 = instance;
        }
        fn_71011a75f0(instance, reinterpret_cast<UnkCancelOwner_ovb0128*>(self->actor));
        fn_7100395474(reinterpret_cast<UnkSelf*>(self), g_unk_71726c8f08, false);
        return 6;
    }
    if (self->actor) {
        void* player = fn_71003729a8(self->actor);
        if (player && fn_7101136308(player))
            return 2;
    }
    return 5;
}
