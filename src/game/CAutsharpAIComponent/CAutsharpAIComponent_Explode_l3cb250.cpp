// CAutsharpAIComponent's unit (572): the Autsharp's explosion. A shock wave description is filled from the
// actor's position and the component's tunable and spawned for the actor, which is then switched off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkShockWaveDesc_l4697e8.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bee38;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bee40;

struct UnkAutsharpTunable_l3cb250 {
    u8 pad_0x0[0x520];
    f32 radius;       // 0x520
    f32 field_0x524;
    f32 field_0x528;
};

// The attack component's tunables (g_tunable_char_class_attack_component).
struct UnkAttackTunables_l3cb250 {
    u8 pad_0x0[0x4c];
    f32 explosion_damage;  // 0x4c
};

// An object with a vtable whose slot 0x180 takes two flags.
struct UnkSwitchable_l3cb250 {
    void** vtable;
};

struct UnkAutsharp_l3cb250 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    UnkAutsharpTunable_l3cb250* tunable;  // 0x146d0
    u8 pad_0x146d8[0x14784 - 0x146d8];
    bool exploded;  // 0x14784
};

// Sets the explosion's damage id and returns the damage that goes with it.
static inline f32 SetDamageId(UnkShockWaveDesc_l4697e8* desc) {
    desc->Damage().damage_id = g_unk_71726bee40;
    return reinterpret_cast<const UnkAttackTunables_l3cb250&>(g_tunable_char_class_attack_component).explosion_damage;
}

void fn_71003cb250(UnkAutsharp_l3cb250* self) {
    self->exploded = true;

    UnkShockWaveDesc_l4697e8 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self->actor)));
    UnkAutsharpTunable_l3cb250* const& tunable = self->tunable;
    desc.Name() = g_unk_71726bee38;
    UnkActor* actor = self->actor;
    base::math::Vector3 position(actor->field_0x44, actor->field_0x54, actor->field_0x64);
    desc.position = position;
    desc.field_0x120 = false;
    const UnkAutsharpTunable_l3cb250* values = tunable;
    desc.radius = values->radius;
    desc.field_0x130 = values->field_0x524;
    desc.field_0x134 = values->field_0x528;
    desc.kind = 1;
    fn_71008c1538(desc.Request(), SetDamageId(&desc));
    desc.tinted = false;
    fn_71009f51f8(&desc, self->actor);
    fn_7100d7b054(self->actor, 0.1f);
    UnkSwitchable_l3cb250* part = static_cast<UnkSwitchable_l3cb250*>(self->actor->field_0x1d0);
    reinterpret_cast<void (*)(UnkSwitchable_l3cb250*, int, int)>(part->vtable[0x180 / 8])(part, 1, 0);
}
