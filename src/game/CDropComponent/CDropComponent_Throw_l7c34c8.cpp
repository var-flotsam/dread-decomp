// CDropComponent's unit: picks the drop an actor gives and throws it: once, or twice when it is one of the two
// drops that stand for a pair of smaller ones. Returns the drop, or null when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CDropComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkActor.h"
#include "game/UnkDroppableTunable.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct CDrop;
struct UnkDropArea_7c21e8;
struct UnkDropComp3_ovb0096;
struct UnkDropCounts_7c21e8;
struct UnkDropOwner_b45a2;
struct UnkDropPart_7c21e8;

f32 fn_71007c7e4c(UnkDropOwner_b45a2* self);
void fn_71007bfc24(CDrop* self, UnkActor* actor, void* arg, f32 g, const CStrId* node_name, f32 h,
                   const Vector3* offset, const Vector3* velocity, bool e, bool f, void* i, const CStrId* j, bool k,
                   bool l);

// The actor's component that chooses its drops itself.
struct UnkDropChooser_l7c34c8 {
    void** vtable;

    void* Choose(void* drops, void* params, void* counts) {
        return reinterpret_cast<void* (*)(UnkDropChooser_l7c34c8*, void*, void*, void*)>(vtable[0x4e0 / 8])(
            this, drops, params, counts);
    }
};

struct UnkDropFlags_l7c34c8 {
    u8 pad_0x0[0x248];
    u8 flags;  // 0x248
};

struct UnkDropActor_l7c34c8 {
    u8 pad_0x0[0x1d0];
    UnkDropFlags_l7c34c8* flags;  // 0x1d0
    u8 pad_0x1d8[0x68];
    UnkDropChooser_l7c34c8* chooser;  // 0x240
};

// The kinds of drop there are, as far as this function tells them apart.
struct UnkDropKinds_l7c34c8 {
    void* field_0x0;
    void* field_0x8;
    void* missile;            // 0x10
    void* missile_big;        // 0x18
    void* power_bomb;         // 0x20
    void* power_bomb_big;     // 0x28
};

struct UnkDropParams_l7c34c8 {
    u8 pad_0x0[0x58];
    f32 max_height;  // 0x58
    u8 pad_0x5c[0x4];
    CStrId node_name;  // 0x60
    Vector3 offset;    // 0x68
    Vector3 velocity;  // 0x74
    u8 pad_0x80[0x9];
    u8 field_0x89;
    u8 field_0x8a;
};

void* fn_71007c34c8(UnkActor* owner, u8* manager, UnkDropPart_7c21e8* part, CStrId* name, UnkDropArea_7c21e8* area,
                    UnkDropCounts_7c21e8* counts) {
    auto* actor = reinterpret_cast<UnkDropActor_l7c34c8*>(owner);
    auto* kinds = reinterpret_cast<UnkDropKinds_l7c34c8*>(manager);
    auto* params = reinterpret_cast<UnkDropParams_l7c34c8*>(part);
    auto* component = reinterpret_cast<UnkDropComp3_ovb0096*>(owner);

    void* drop;
    if (UnkDropChooser_l7c34c8* chooser = actor->chooser)
        drop = chooser->Choose(kinds, params, counts);
    else
        drop = fn_71007c4c94(component, kinds, params, counts);

    s32 times = 1;
    if (g_tunable_droppable_billboard.bMissileBigDeprecated && drop == kinds->missile_big) {
        drop = kinds->missile;
        times = 2;
    }
    if (g_tunable_droppable_billboard.bPowerBombBigDeprecated && drop == kinds->power_bomb_big) {
        drop = kinds->power_bomb;
        times = 2;
    }
    if (drop) {
        do {
            CVector3D dir;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 0.0f;
            f32 distance;
            fn_71007c4a54(component, params, &dir, &distance, reinterpret_cast<u32*>(area));
            f32 time = fn_71007c7e4c(reinterpret_cast<UnkDropOwner_b45a2*>(params));
            Vector3 velocity = params->velocity;
            if (drop == kinds->field_0x0 || drop == kinds->field_0x8)
                velocity.z += 2.0f * (params->max_height > 1.0f ? params->max_height : 1.0f);
            fn_71007bfc24(static_cast<CDrop*>(drop), owner, &dir, distance, &params->node_name, time, &params->offset, &velocity,
                          params->field_0x89 != 0, params->field_0x8a != 0, owner, name, false,
                          actor->flags ? (actor->flags->flags >> 2) & 1 : false);
        } while (--times != 0);
    }
    return drop;
}
