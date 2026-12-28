// CCoreXAIComponent's unit (tools/tu_map.py unit 759): after the boss step, disables the owner's component at
// +0x1f0, spawns an X parasite where the owner is, and sends it to a point above the middle of the arena, which
// its blackboard gets as a CVector3D.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CCoreXAIComponent.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXParasiteMode_A3_b75.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPropertyName;

// The parasite's actor definition, and the property its target goes under.
extern CStrId g_unk_71726d90c0 __attribute__((visibility("hidden")));
extern UnkPropertyName g_unk_71726d90c8 __attribute__((visibility("hidden")));

// As src/game/CDaivoSpitAttack/fn_71004dc590.cpp defines it: points the parasite at its spawner.
struct UnkSelf_71006eb484;
void fn_71006eb484(UnkSelf_71006eb484* self, UnkWeakTarget* other);

// The string an id stands for.
struct UnkIdString_l4dadec {
    u8 pad_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkSpawnType_l4dadec {
    u32 id;
};

struct UnkCoreXAI_l4dadec {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x149a8 - 0x38];
    f32 arena_left;    // 0x149a8
    f32 arena_bottom;  // 0x149ac
    f32 arena_right;   // 0x149b0
};
static_assert(__builtin_offsetof(UnkCoreXAI_l4dadec, arena_left) == 0x149a8, "layout");

static inline Vector3 PositionOf(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Spawns the actor `id` names; `path` is its string.
static inline UnkActor* Spawn(UnkActorDefFactory* factory, const char* path, CStrId& id, const UnkSpawnType_l4dadec& type) {
    return reinterpret_cast<UnkActor*>(
        fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

static inline void SetMode(UnkXParasiteAI* ai, u32 kind) {
    UnkXParasiteMode_A3_b75 mode;
    mode.kind = kind;
    fn_71006e9384(ai, &mode);
}

void fn_71004dadec(UnkCoreXAI_l4dadec* self, void* arg) {
    fn_71003aea40(reinterpret_cast<UnkBossAIComponent*>(self), arg);
    if (void* component = self->owner->field_0x1f0)
        fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), false);

    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkIdString_l4dadec* name = reinterpret_cast<UnkIdString_l4dadec*>(g_unk_71726d90c0.data);
    ++name->use_count;
    const char* path = name->text;
    const UnkSpawnType_l4dadec type = {g_unk_7172a0ba48};
    UnkActor* parasite = Spawn(factory, path, g_unk_71726d90c0, type);
    if (!parasite)
        return;
    {
        const Vector3 position = PositionOf(self->owner);
        parasite->vf_0xd0(&position, true);
    }
    UnkXParasiteAI* ai = fn_71004daf78(parasite);
    if (!ai)
        return;

    const f32 x = self->arena_left + (self->arena_right - self->arena_left) * 0.5f;
    const f32 y = self->arena_bottom + 500.0f;
    CVector3D target = {x, y, 0.0f};
    SetMode(ai, 3);
    fn_71006ea3fc(ai, false);
    ai->field_0x14724 = 4;
    fn_71006eb484(reinterpret_cast<UnkSelf_71006eb484*>(ai), reinterpret_cast<UnkWeakTarget*>(self));

    CBlackboard::CSection* section = fn_71010472e0(&ai->blackboard, g_unk_71726b7cb8);
    if (section && !ai->blackboard.field_0xe8) {
        UnkTypedValue value;
        value.type = base::reflection::ValueType<CVector3D>();
        value.value = &target;
        fn_7100332c80(section, &g_unk_71726d90c8, &value);
    }
}
