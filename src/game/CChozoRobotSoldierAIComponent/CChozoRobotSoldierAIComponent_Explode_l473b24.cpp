// CChozoRobotSoldierAIComponent's unit: the soldier's explosion. Clears a timeline entry of the owner, then
// fills a shock wave description from the soldier's tunables, the owner's position and its elite flag and
// spawns it for the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/CShockWaveComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1370.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726cca08;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726cca10;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726cca18;
__attribute__((visibility("hidden"))) extern char g_unk_71726cca50[];

struct UnkShockWaveSize_l473b24 {
    f32 radius;
    f32 field_0x4;
    f32 field_0x8;
};

struct UnkRobotSoldierTuning_l473b24 {
    u8 pad_0x0[0x30];
    UnkShockWaveSize_l473b24 size;  // 0x30
};

struct UnkRobotSoldierAttackTunables_l473b24 {
    u8 pad_0x0[0xe0];
    f32 damage;  // 0xe0
    u8 pad_0xe4[0x18];
    f32 damage_elite;  // 0xfc
};

struct UnkRobotSoldierAI_l473b24 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

struct UnkRobotSoldierComponent_l473b24 {
    u8 pad_0x0[0x27790];
    bool elite;  // 0x27790
};

struct UnkPoint_l473b24 {
    f32 x;
    f32 y;
    f32 z;
};

// The shock wave description fn_71009f35b0 builds and fn_71003cc474 destroys.
struct UnkShockWaveDesc_l473b24 {
    u8 pad_0x0[0x8];
    u8 damage[0x28];  // 0x8
    bool field_0x30;
    u8 pad_0x31[0xc0 - 0x31];
    base::global::StringPoolEntry* effect;  // 0xc0: a string id
    u8 pad_0xc8[0x10c - 0xc8];
    u32 kind;  // 0x10c
    u8 pad_0x110[0x4];
    UnkPoint_l473b24 position;  // 0x114
    u8 pad_0x120[0x4];
    f32 radius;  // 0x124
    u8 pad_0x128[0x4];
    f32 angle;  // 0x12c
    f32 field_0x130;
    f32 field_0x134;
    u8 pad_0x138[0x188 - 0x138];
    WeakHandle* owner;  // 0x188
    bool tinted;        // 0x190
    u8 pad_0x191[0x1b0 - 0x191];
    base::global::StringPoolEntry* name;  // 0x1b0: a string id
    u8 pad_0x1b8[0x210 - 0x1b8];

    UnkShockWaveDesc_l473b24() { fn_71009f35b0(reinterpret_cast<char*>(this)); }
    ~UnkShockWaveDesc_l473b24() { fn_71003cc474(reinterpret_cast<UnkShockWaveMember*>(this)); }

    CStrId& Effect() { return reinterpret_cast<CStrId&>(effect); }
    CStrId& Name() { return reinterpret_cast<CStrId&>(name); }
};
static_assert(sizeof(UnkShockWaveDesc_l473b24) == 0x210, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l473b24, field_0x130) == 0x130, "");
static_assert(__builtin_offsetof(UnkShockWaveDesc_l473b24, name) == 0x1b0, "");

struct UnkShockWaveDesc_l4697e8;

// Sets the explosion's effect and returns the damage that goes with it.
static inline f32 SetEffect(UnkShockWaveDesc_l473b24* desc, bool elite) {
    const UnkRobotSoldierAttackTunables_l473b24& attack =
        reinterpret_cast<const UnkRobotSoldierAttackTunables_l473b24&>(g_tunable_char_class_attack_component);
    if (elite) {
        desc->Effect() = g_unk_71726cca18;
        return attack.damage_elite;
    }
    desc->Effect() = g_unk_71726cca10;
    return attack.damage;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100473b24(UnkRobotSoldierAI_l473b24* self) {
    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        if (fn_7100a2c13c(timeline, &g_unk_71016497f0))
            fn_7100a2b7b8(timeline, &g_unk_71016497f0);
    }
    UnkShockWaveSize_l473b24 size = reinterpret_cast<const UnkRobotSoldierTuning_l473b24&>(g_tunable_char_class_chozo_robot_soldier_ai_component).size;

    UnkShockWaveDesc_l473b24 desc;
    UnkActor* owner = self->owner;
    AssignRef(&desc.owner, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(owner)));
    desc.Name() = g_unk_71726cca08;
    owner = self->owner;
    UnkPoint_l473b24 position = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    desc.radius = size.radius;
    desc.position = position;
    desc.field_0x130 = size.field_0x4;
    desc.field_0x134 = size.field_0x8;
    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2];
    f32 angle = facing > -0.001f ? 1.5707964f : -1.5707964f;
    desc.kind = 1;
    desc.angle = angle;

    base::reflection::ReflectedObject* component =
        static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    const base::reflection::CType* type = component->refl_GetDynamicClass();
    fn_710046ea2c();
    bool isSoldier = fn_710009d50c(type, reinterpret_cast<const base::reflection::CType*>(g_unk_71726cca50));
    UnkRobotSoldierComponent_l473b24* soldier =
        isSoldier ? reinterpret_cast<UnkRobotSoldierComponent_l473b24*>(component) : nullptr;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(desc.damage), SetEffect(&desc, soldier->elite));
    desc.field_0x30 = true;
    desc.tinted = false;
    fn_71009f51f8(reinterpret_cast<UnkShockWaveDesc_l4697e8*>(&desc), self->owner);
}
