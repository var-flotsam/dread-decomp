// CAutsharpAIComponent's unit (572): the Autsharp's explosion. A shock wave description is filled from the
// actor's position and the component's tunable and spawned for the actor, which is then switched off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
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

struct UnkPoint_l3cb250 {
    f32 x;
    f32 y;
    f32 z;
};

// An object with a vtable whose slot 0x180 takes two flags.
struct UnkSwitchable_l3cb250 {
    void** vtable;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l3cb250 {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];                        // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_l3cb250 position;  // 0x114
    bool field_0x120;
    u8 pad_0x121[0x3];
    f32 radius;  // 0x124
    u8 pad_0x128[0x8];
    f32 field_0x130;
    f32 field_0x134;
    u8 pad_0x138[0x188 - 0x138];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x210 - 0x1b8];

    UnkShockWaveDesc_l3cb250() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l3cb250() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l3cb250) == 0x210, "");

struct UnkShockWaveDesc_l4697e8;

struct UnkAutsharp_l3cb250 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    UnkAutsharpTunable_l3cb250* tunable;  // 0x146d0
    u8 pad_0x146d8[0x14784 - 0x146d8];
    bool exploded;  // 0x14784
};

// Sets the explosion's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_l3cb250* desc) {
    desc->Effect() = g_unk_71726bee40;
    return reinterpret_cast<const UnkAttackTunables_l3cb250&>(g_tunable_char_class_attack_component).explosion_damage;
}

void fn_71003cb250(UnkAutsharp_l3cb250* self) {
    self->exploded = true;

    UnkShockWaveDesc_l3cb250 desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self->actor)));
    UnkAutsharpTunable_l3cb250* const& tunable = self->tunable;
    desc.Name() = g_unk_71726bee38;
    UnkActor* actor = self->actor;
    UnkPoint_l3cb250 position = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    desc.position = position;
    desc.field_0x120 = false;
    const UnkAutsharpTunable_l3cb250* values = tunable;
    desc.radius = values->radius;
    desc.field_0x130 = values->field_0x524;
    desc.field_0x134 = values->field_0x528;
    desc.kind = 1;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc));
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->actor);
    fn_7100d7b054(self->actor, 0.1f);
    UnkSwitchable_l3cb250* part = static_cast<UnkSwitchable_l3cb250*>(self->actor->field_0x1d0);
    reinterpret_cast<void (*)(UnkSwitchable_l3cb250*, int, int)>(part->vtable[0x180 / 8])(part, 1, 0);
}
