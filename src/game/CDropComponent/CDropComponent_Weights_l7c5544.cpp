// CDropComponent (unit 1223): rebalances the drop weights of the six drop kinds, favouring life drops
// when the actor's life is low.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/CDropComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkActor.h"
#include "game/UnkDroppableTunable.h"

// One drop kind: its weight.
struct UnkDropKind_7c5544 {
    u8 pad_0x0[0x484];
    f32 weight;  // 0x484

    f32 GetWeight() const { return weight; }
    void SetWeight(f32 value) { weight = value; }
};

// The six drop kinds: life, big life, then the others.
struct UnkDropKinds_7c5544 {
    UnkDropKind_7c5544* kinds[6];
};

// The drop request: two chances, one of which must be positive.
struct UnkDropRequest_7c5544 {
    u8 pad_0x0[0x14];
    f32 field_0x14;  // 0x14
    f32 field_0x18;  // 0x18
};

// The life drops already pending.
struct UnkPendingDrops_7c5544 {
    u8 pad_0x0[0x18];
    u32 life;     // 0x18
    u32 lifeBig;  // 0x1c
};

// The actor's life component: its current life.
struct UnkLifeComponent_7c5544 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

// The life the pending life drops give.
static inline f32 PendingLife(f32 life, f32 lifeBig) {
    return g_tunable_droppable_billboard.fLifeAmount * life + g_tunable_droppable_billboard.fLifeBigAmount * lifeBig;
}

// The most life that counts as critical.
static inline f32 CriticalLife() {
    return g_tunable_drop_component.fCriticalHealthRuleMaxLife;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71007c5544(UnkDropKinds_7c5544* drops, UnkActor* actor, const UnkDropRequest_7c5544* request,
                   const UnkPendingDrops_7c5544* pending) {
    if (request->field_0x14 <= 0.0f && request->field_0x18 <= 0.0f)
        return;
    UnkLifeComponent_7c5544* lifeComp = static_cast<UnkLifeComponent_7c5544*>(actor->field_0x1b8);
    if (!lifeComp)
        return;
    const CDropComponent::CTunableDropComponent& tunable = g_tunable_drop_component;
    f32 life = lifeComp->life;
    f32 maxLife = tunable.fLowHealthRuleMaxLife;
    if (life > maxLife)
        return;
    if (tunable.bSkipCriticalHealthRuleTakingCurrentDropsIntoAccount) {
        if ((maxLife - life) + PendingLife(pending->life, pending->lifeBig) > maxLife)
            return;
    }

    UnkDropKind_7c5544** kinds = drops->kinds;
    // The pending life drops already fill the life up.
    bool covered = tunable.bApplyLowHealthRuleCountingPreviousDrops && life <= CriticalLife() &&
                   (maxLife - life) - PendingLife(pending->life, pending->lifeBig) <= 0.0f;
    bool critical = !covered && !(life > CriticalLife());
    if (critical) {
        kinds[2]->SetWeight(0.0f);
        kinds[3]->SetWeight(0.0f);
        kinds[4]->SetWeight(0.0f);
        kinds[5]->SetWeight(0.0f);
    } else {
        f32 lifeWeight = kinds[0]->GetWeight() + kinds[1]->GetWeight();
        f32 otherWeight =
            kinds[2]->GetWeight() + kinds[3]->GetWeight() + kinds[4]->GetWeight() + kinds[5]->GetWeight();
        f32 total = lifeWeight + otherWeight;
        if (total > 0.0f) {
            f32 lifeShare = lifeWeight / total;
            if (lifeShare > 0.0f) {
                f32 scale = 0.75f / lifeShare;
                kinds[0]->SetWeight(kinds[0]->GetWeight() * scale);
                kinds[1]->SetWeight(kinds[1]->GetWeight() * scale);
            }
            f32 otherShare = otherWeight / total;
            if (otherShare > 0.0f) {
                f32 scale = (1.0f - 0.75f) / otherShare;
                kinds[2]->SetWeight(kinds[2]->GetWeight() * scale);
                kinds[3]->SetWeight(kinds[3]->GetWeight() * scale);
                kinds[4]->SetWeight(kinds[4]->GetWeight() * scale);
                kinds[5]->SetWeight(kinds[5]->GetWeight() * scale);
            }
        }
    }

    // Of the life drops, about a third are small ones.
    f32 sum = kinds[0]->GetWeight() + kinds[1]->GetWeight();
    f32 lifeShare = kinds[0]->GetWeight() / sum;
    f32 bigShare = kinds[1]->GetWeight() / sum;
    if (lifeShare > 0.0f) {
        f32 scale = (1.0f - 0.66f) / lifeShare;
        kinds[0]->SetWeight(kinds[0]->GetWeight() * scale);
    }
    if (bigShare > 0.0f) {
        f32 scale = 0.66f / bigShare;
        kinds[1]->SetWeight(kinds[1]->GetWeight() * scale);
    }
}
