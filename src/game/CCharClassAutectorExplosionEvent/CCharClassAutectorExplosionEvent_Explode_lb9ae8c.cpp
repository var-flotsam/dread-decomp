// CCharClassAutectorExplosionEvent's unit (1745): the explosion. A shock wave description is filled from
// the Autector's tunables, the actor's position and the explosion's damage id and damage, spawned for the
// actor and destroyed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CCharClassAutectorAIComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkShockWaveDesc_l4697e8.h"
#include "game/UnkTU1370.h"
#include "game/UnkTUProperty.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_717276aad8;
__attribute__((visibility("hidden"))) extern CStrId g_unk_717276aae0;

// The Autector's tunable, g_tunable_char_class_autector_ai_component.
struct UnkAutectorTunable_lb9ae8c : UnkTunable {
    u8 pad_0x8[0x24 - 0x8];
    f32 radius;  // 0x24
    f32 field_0x28;
    f32 field_0x2c;
};

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_lb9ae8c {
    u8 pad_0x0[0x38];
    f32 explosion_damage;  // 0x38
};

// Spawns the shock wave described for its owner.

// Sets the explosion's damage id and returns the damage that goes with it.
static inline f32 SetDamageId(UnkShockWaveDesc_l4697e8* desc) {
    desc->Damage().damage_id = g_unk_717276aad8;
    return reinterpret_cast<const UnkAttackTunables_lb9ae8c&>(g_tunable_char_class_attack_component).explosion_damage;
}

struct UnkAutectorExplosionEvent_lb9ae8c;

// What the event is given: the actor that explodes.
struct UnkExplosionContext_lb9ae8c {
    UnkActor* actor;
};

void fn_7100b9ae8c(UnkAutectorExplosionEvent_lb9ae8c* self, UnkExplosionContext_lb9ae8c* context) {
    const UnkAutectorTunable_lb9ae8c& tunable = static_cast<const UnkAutectorTunable_lb9ae8c&>(g_tunable_char_class_autector_ai_component);

    UnkShockWaveDesc_l4697e8 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(context->actor)));
    desc.Name() = g_unk_717276aae0;
    UnkActor* actor = context->actor;
    base::math::Vector3 position(actor->field_0x44, actor->field_0x54, actor->field_0x64);
    desc.position = position;
    desc.kind = 1;
    desc.radius = tunable.radius;
    desc.field_0x130 = tunable.field_0x28;
    desc.field_0x134 = tunable.field_0x2c;
    desc.field_0x120 = false;
    fn_71008c1538(desc.Request(), SetDamageId(&desc));
    desc.tinted = false;
    fn_71009f51f8(&desc, context->actor);
}
