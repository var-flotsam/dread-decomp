// CCharClassAutectorExplosionEvent's unit (1745): the explosion. A shock wave description is filled from
// the Autector's tunables, the actor's position and the explosion's effect and damage, spawned for the
// actor and destroyed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CCharClassAutectorAIComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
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

struct UnkPoint_lb9ae8c {
    f32 x;
    f32 y;
    f32 z;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_lb9ae8c {
    u8 pad_0x0[0x8];
    u8 damage[0xb8];                        // 0x8
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_lb9ae8c position;  // 0x114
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

    UnkShockWaveDesc_lb9ae8c() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_lb9ae8c() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_lb9ae8c) == 0x210, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_lb9ae8c, field_0x130) == 0x130, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_lb9ae8c, name) == 0x1b0, "");

struct UnkShockWaveDesc_l4697e8;

// Spawns the shock wave described for its owner.

// Sets the explosion's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_lb9ae8c* desc) {
    desc->Effect() = g_unk_717276aad8;
    return reinterpret_cast<const UnkAttackTunables_lb9ae8c&>(g_tunable_char_class_attack_component).explosion_damage;
}

struct UnkAutectorExplosionEvent_lb9ae8c;

// What the event is given: the actor that explodes.
struct UnkExplosionContext_lb9ae8c {
    UnkActor* actor;
};

void fn_7100b9ae8c(UnkAutectorExplosionEvent_lb9ae8c* self, UnkExplosionContext_lb9ae8c* context) {
    const UnkAutectorTunable_lb9ae8c& tunable = static_cast<const UnkAutectorTunable_lb9ae8c&>(g_tunable_char_class_autector_ai_component);

    UnkShockWaveDesc_lb9ae8c desc;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(context->actor)));
    desc.Name() = g_unk_717276aae0;
    UnkActor* actor = context->actor;
    UnkPoint_lb9ae8c position = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    desc.position = position;
    desc.kind = 1;
    desc.radius = tunable.radius;
    desc.field_0x130 = tunable.field_0x28;
    desc.field_0x134 = tunable.field_0x2c;
    desc.field_0x120 = false;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc));
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), context->actor);
}
