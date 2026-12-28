// CDropComponent unit (tools/tu_map.py unit 1223): picks what an actor drops: sets the drop kinds' weights from
// the drop values and what the player lacks, balances them, and draws one kind within the limits (or past them
// when nothing is left under them).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDroppableComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU695.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkDropComp3_ovb0096;
struct UnkDropInventory_l7c5344;
struct UnkDropSlot_l7c5344;
struct UnkDropValues_l7c5344;
struct UnkDropKinds_7c5544;
struct UnkDropRequest_7c5544;
struct UnkPendingDrops_7c5544;
struct UnkDropKind_l7c5754;
struct UnkDropKinds_l7c5754;
struct UnkDropLimits_l7c5754;
extern const u32 g_unk_710164aae8;  // the most there may be
void fn_71007c5344(UnkDropInventory_l7c5344* self, UnkDropSlot_l7c5344** slots, const UnkDropValues_l7c5344* drop);
void fn_71007c5544(UnkDropKinds_7c5544* drops, UnkActor* actor, const UnkDropRequest_7c5544* request,
                   const UnkPendingDrops_7c5544* pending);
UnkDropKind_l7c5754* fn_71007c5754(UnkDropKinds_l7c5754* self, UnkInventory* inventory, UnkDropLimits_l7c5754* limits,
                                   bool ignore_limits);

struct UnkDropKind_l7c4c94 {
    u8 pad_0x0[0x484];
    f32 weight;

    f32 GetWeight() const { return weight; }
    void SetWeight(f32 value) { weight = value; }
};

struct UnkDropKinds_l7c4c94 {
    UnkDropKind_l7c4c94* kinds[8];
};

// The weights a drop starts from.
struct UnkDropValues_l7c4c94 {
    u8 pad_0x0[0x14];
    f32 weights[6];
};

struct UnkDropLimits_l7c4c94 {
    u32 max[6];
};

// The drop component's definition.
struct UnkDropDef_l7c4c94 {
    u8 pad_0x0[0x1a8];
    bool field_0x1a8;  // drops do not depend on what the player lacks
};

// The state at +0x1b8 of the actor.
struct UnkDropState_l7c4c94 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
    u8 pad_0x74[0x110 - 0x74];
    u8 flags;  // 0x110
};

static inline bool IsBossAI_l7c4c94(UnkActor* actor) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524());
}
static inline bool IsCentralUnitAI_l7c4c94(UnkActor* actor) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71004030f4());
}
static inline bool IsRobotSoldierAI_l7c4c94(UnkActor* actor) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c());
}
static inline UnkDropState_l7c4c94* State_l7c4c94(UnkActor* actor) {
    return static_cast<UnkDropState_l7c4c94*>(actor->field_0x1b8);
}

// Whether the actor is a boss at the end of its fight in the mode `special` names; a robot soldier is none.
static inline bool IsEndingBoss_l7c4c94(UnkActor* actor, bool special) {
    return actor && special && State_l7c4c94(actor) && State_l7c4c94(actor)->field_0x70 == 2 &&
           (IsBossAI_l7c4c94(actor) || IsCentralUnitAI_l7c4c94(actor)) && !IsRobotSoldierAI_l7c4c94(actor);
}

static inline UnkManager_71726af468* Manager_l7c4c94() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// Whether the player has power bombs; the item's id is built on first use.
static inline bool HasPowerBombs_l7c4c94(UnkInventory* inventory) {
    CGameBBPropID& id = ItemQualifiedId(g_unk_717275a818);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(g_unk_717275a818), base::global::CStrId::Empty());
    return fn_71011428bc(inventory, id);
}

// Gives the kinds the weights the drop starts from; the last two only with power bombs.
static inline void SetWeights_l7c4c94(UnkDropKinds_l7c4c94* drops, const UnkDropValues_l7c4c94* values,
                                      UnkInventory* inventory) {
    drops->kinds[0]->SetWeight(values->weights[0]);
    drops->kinds[1]->SetWeight(values->weights[1]);
    drops->kinds[2]->SetWeight(values->weights[2]);
    drops->kinds[3]->SetWeight(values->weights[3]);
    if (HasPowerBombs_l7c4c94(inventory)) {
        drops->kinds[4]->SetWeight(values->weights[4]);
        drops->kinds[5]->SetWeight(values->weights[5]);
    }
}

// Takes the power bomb kinds away while the actor's state asks for it.
static inline void ClearPowerBombs_l7c4c94(UnkActor* actor, UnkDropKinds_l7c4c94* drops) {
    if (drops->kinds[4]->GetWeight() > 0.0f || drops->kinds[5]->GetWeight() > 0.0f) {
        UnkDropState_l7c4c94* state = State_l7c4c94(actor);
        if (state && state->field_0x70 == 2 && (state->flags & 0x20)) {
            drops->kinds[4]->SetWeight(0.0f);
            drops->kinds[5]->SetWeight(0.0f);
        }
    }
}

static inline UnkDropKind_l7c5754* Pick_l7c4c94(UnkDropKinds_l7c4c94* drops, UnkInventory* inventory,
                                                UnkDropLimits_l7c4c94* limits, bool ignore_limits) {
    return fn_71007c5754(reinterpret_cast<UnkDropKinds_l7c5754*>(drops), inventory,
                         reinterpret_cast<UnkDropLimits_l7c5754*>(limits), ignore_limits);
}

void* fn_71007c4c94(UnkDropComp3_ovb0096* self, void* type, void* params, void* extra) {
    auto* actor = reinterpret_cast<UnkActor*>(self);
    auto* drops = static_cast<UnkDropKinds_l7c4c94*>(type);
    auto* values = static_cast<const UnkDropValues_l7c4c94*>(params);
    auto* limits = static_cast<UnkDropLimits_l7c4c94*>(extra);

    if (IsEndingBoss_l7c4c94(actor, g_unk_71726bc570->field_0xb8))
        return nullptr;
    if (static_cast<u32>(g_unk_717271ab44) >= g_unk_710164aae8)
        return nullptr;

    ReflectedObject* object = *reinterpret_cast<ReflectedObject**>(fn_71004dad10(actor) + 0x10);
    auto* def = reinterpret_cast<UnkDropDef_l7c4c94*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_71007be344()) ? object : nullptr);
    const bool all = def->field_0x1a8;
    UnkActor* target = actor ? fn_7100d7c990(actor) : nullptr;
    if (!target)
        return nullptr;
    UnkInventory* inventory = target->field_0x270;
    if (!inventory)
        return nullptr;

    for (u32 i = 0; i < 8; i++)
        drops->kinds[i]->SetWeight(0.0f);
    if (all) {
        SetWeights_l7c4c94(drops, values, inventory);
    } else {
        fn_71007c5344(reinterpret_cast<UnkDropInventory_l7c5344*>(inventory),
                      reinterpret_cast<UnkDropSlot_l7c5344**>(drops->kinds),
                      reinterpret_cast<const UnkDropValues_l7c5344*>(values));
    }
    ClearPowerBombs_l7c4c94(actor, drops);

    const f32 bombs = drops->kinds[4]->GetWeight() + drops->kinds[5]->GetWeight();
    if (bombs != 0.0f) {
        const f32 others = drops->kinds[0]->GetWeight() + drops->kinds[1]->GetWeight() +
                           drops->kinds[2]->GetWeight() + drops->kinds[3]->GetWeight();
        const f32 share = bombs * others;
        f32 total = others + share;
        if (total == 0.0f)
            total = 1.0f;
        const f32 part_a = drops->kinds[4]->GetWeight() / bombs;
        const f32 part_b = drops->kinds[5]->GetWeight() / bombs;
        const f32 new_a = part_a * share;
        const f32 new_b = part_b * share;
        drops->kinds[0]->SetWeight(drops->kinds[0]->GetWeight() / total);
        drops->kinds[1]->SetWeight(drops->kinds[1]->GetWeight() / total);
        drops->kinds[2]->SetWeight(drops->kinds[2]->GetWeight() / total);
        drops->kinds[3]->SetWeight(drops->kinds[3]->GetWeight() / total);
        drops->kinds[4]->SetWeight(new_a / total);
        drops->kinds[5]->SetWeight(new_b / total);
    }
    fn_71007c5544(reinterpret_cast<UnkDropKinds_7c5544*>(drops), target,
                  reinterpret_cast<const UnkDropRequest_7c5544*>(values),
                  reinterpret_cast<const UnkPendingDrops_7c5544*>(limits));
    if (drops->kinds[0]->GetWeight() + drops->kinds[1]->GetWeight() + drops->kinds[2]->GetWeight() +
            drops->kinds[3]->GetWeight() + drops->kinds[4]->GetWeight() + drops->kinds[5]->GetWeight() ==
        0.0f) {
        SetWeights_l7c4c94(drops, values, inventory);
        ClearPowerBombs_l7c4c94(actor, drops);
    }

    if (g_unk_71726bc570->field_0xb8 && IsRobotSoldierAI_l7c4c94(actor)) {
        if (!fn_7100475564(reinterpret_cast<UnkNodeSet695_b43a1*>(Manager_l7c4c94()->pad_0x0 + 0x228))) {
            limits->max[0] = 2;
            limits->max[1] = 2;
            limits->max[2] = 6;
            limits->max[3] = 0;
            limits->max[4] = 0;
            limits->max[5] = 0;
            drops->kinds[0]->SetWeight(0.5f);
            drops->kinds[1]->SetWeight(0.5f);
            drops->kinds[2]->SetWeight(1.0f);
            drops->kinds[3]->SetWeight(0.0f);
            return Pick_l7c4c94(drops, inventory, limits, false);
        }
    }
    if (UnkDropKind_l7c5754* kind = Pick_l7c4c94(drops, inventory, limits, false))
        return kind;
    SetWeights_l7c4c94(drops, values, inventory);
    ClearPowerBombs_l7c4c94(actor, drops);
    return Pick_l7c4c94(drops, inventory, limits, true);
}
