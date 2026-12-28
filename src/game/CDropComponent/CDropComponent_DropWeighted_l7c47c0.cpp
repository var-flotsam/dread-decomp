// CDropComponent (unit 1223): makes the component's tries at dropping something at a place. Each try that comes off
// picks one of two kinds of drop by their weights and throws it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CDrop.h"
#include "game/CDropComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2562.h"
#include "types.h"

using base::math::CVector3D;

struct UnkDropArea_7c21e8;
struct UnkDropComp3_ovb0096;
struct UnkDropOwner_b45a2;
struct UnkDropPart_7c21e8;
struct UnkDropVec3_b44a2;

struct UnkDropAI_7c47c0 {
    u8 pad_0x0[0x14698];
    bool field_0x14698;
};

struct UnkDropFlags_7c47c0 {
    u8 pad_0x0[0x248];
    u8 flags;  // 0x248
};

struct UnkDropActor_7c47c0 {
    u8 pad_0x0[0x1d0];
    UnkDropFlags_7c47c0* flags;  // 0x1d0
    u8 pad_0x1d8[0x68];
    UnkDropAI_7c47c0* ai;  // 0x240
};

struct UnkDropPart_7c47c0 {
    s32 total;  // 0x0
    s32 count;  // 0x4
    u8 pad_0x8[0x3c];
    f32 chance;         // 0x44: of a try coming to nothing
    f32 second_weight;  // 0x48
    f32 first_weight;   // 0x4c
};

struct UnkDropComp_7c47c0 {
    u8 pad_0x0[0x20];
    bool enabled;  // 0x20
    u8 pad_0x21[0xf];
    UnkDropActor_7c47c0* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkDropPart_7c47c0 part;  // 0x40
};

struct UnkDropArea_7c47c0 {
    u8 field_0x0[0x20];
};

struct UnkDropManager_7c47c0 {
    u8 pad_0x0[0x7878];
    void* first;   // 0x7878
    void* second;  // 0x7880
};

f32 fn_71007c7e4c(UnkDropOwner_b45a2* self);

// The game's one drop manager, made on first use.
static inline UnkDropManager_7c47c0* DropManager_l7c47c0() {
    UnkDropManager_7c47c0*& manager = reinterpret_cast<UnkDropManager_7c47c0*&>(g_unk_71726eb3e8);
    UnkDropManager_7c47c0* instance = manager;
    if (!instance) {
        instance = static_cast<UnkDropManager_7c47c0*>(AllocateObject(0xa0f8, 0x3f));
        fn_7100e211cc(instance);
        manager = instance;
    }
    return instance;
}

static inline f32 RandomUnit_l7c47c0() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l7c47c0(const f32& min, const f32& max) {
    return RandomUnit_l7c47c0() * (max - min) + min;
}

// Whether v is outside [-0.00001, 0.00001] (or not a number).
static inline bool NotNearZero_l7c47c0(f32 v) {
    return !(v + 0.00001f >= 0.0f) || !(v - 0.00001f <= 0.0f);
}

// One of the two kinds of drop, picked by the weights; null when they have none.
static inline void* PickKind_l7c47c0(const UnkDropPart_7c47c0& part) {
    UnkDropManager_7c47c0* manager = DropManager_l7c47c0();
    f32 sum = part.first_weight + part.second_weight;
    if (sum <= 0.0f)
        return nullptr;
    f32 roll = RandomRange_l7c47c0(0.0f, sum);
    roll -= part.first_weight;
    if (roll < 0.0f || !NotNearZero_l7c47c0(roll))
        return manager->first;
    roll -= part.second_weight;
    if (roll < 0.0f || !NotNearZero_l7c47c0(roll))
        return manager->second;
    return nullptr;
}

void fn_71007c47c0(UnkDropSpawnComp_ovb0096* component, const base::math::Vector3* pos) {
    UnkDropComp_7c47c0* self = reinterpret_cast<UnkDropComp_7c47c0*>(component);
    if (g_tunable_drop_component.bForceNoDrop)
        return;
    UnkDropAI_7c47c0* ai = self->owner->ai;
    if (ai && ai->field_0x14698)
        return;
    if (!self->enabled)
        return;

    UnkDropPart_7c47c0* part = &self->part;
    UnkDropArea_7c47c0 area;
    fn_71007c2ac8(reinterpret_cast<UnkActor*>(self->owner), reinterpret_cast<UnkDropPart_7c21e8*>(part),
                  reinterpret_cast<UnkDropArea_7c21e8*>(&area));

    const s32 total = part->total;
    s32 done = 0;
    for (s32 i = 0; part->count > i; ++i) {
        // A try is made when no more may fail, or else by chance.
        if (total - part->count - done + i >= 0 || part->chance < RandomRange_l7c47c0(0.0f, 1.0f)) {
            void* drop = PickKind_l7c47c0(*part);
            if (drop) {
                CVector3D dir;
                dir.x = 0.0f;
                dir.y = 0.0f;
                dir.z = 0.0f;
                f32 distance;
                fn_71007c4a54(reinterpret_cast<UnkDropComp3_ovb0096*>(self->owner), part, &dir, &distance,
                              reinterpret_cast<u32*>(&area));
                f32 time = fn_71007c7e4c(reinterpret_cast<UnkDropOwner_b45a2*>(part));
                f32 s = distance;
                UnkDropActor_7c47c0* owner = self->owner;
                bool flag = owner && owner->flags ? (owner->flags->flags >> 2) & 1 : false;
                fn_71007c0284(drop, owner, reinterpret_cast<const UnkDropVec3_b44a2*>(pos), &dir, false, flag, s,
                              time);
            }
            ++done;
        }
    }
}
