// CDropComponent (unit 1223): rebalances the drop weights of the six drop kinds, favouring life drops
// when the actor's life is low. Names and layouts are placeholders.
#include "types.h"
#include "game/CDropComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkActor.h"
#include "game/UnkDroppableTunable.h"

// One drop kind: its weight.
struct UnkDropKind_7c5544 {
    u8 pad_0x0[0x484];
    f32 weight;  // 0x484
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

// The drop component's tunable (g_unk_717271b668).
struct UnkDropTunable_7c5544 : UnkTunable {
    u8 pad_0x8[0x28];
    f32 maxLife;            // 0x30
    f32 lowLife;            // 0x34
    bool capByPending;      // 0x38
    bool onlyLifeWhenLow;   // 0x39
};

// The life the pending life drops give.
static inline f32 PendingLife(const UnkPendingDrops_7c5544* pending) {
    return g_unk_71727c10c8.fLifeAmount * pending->life + g_unk_71727c10c8.fLifeBigAmount * pending->lifeBig;
}

void fn_71007c5544(UnkDropKinds_7c5544* drops, UnkActor* actor, const UnkDropRequest_7c5544* request,
                   const UnkPendingDrops_7c5544* pending) {
    if (request->field_0x14 <= 0.0f && request->field_0x18 <= 0.0f)
        return;
    UnkLifeComponent_7c5544* lifeComp = static_cast<UnkLifeComponent_7c5544*>(actor->field_0x1b8);
    if (!lifeComp)
        return;
    const UnkDropTunable_7c5544& tunable = reinterpret_cast<const UnkDropTunable_7c5544&>(g_unk_717271b668);
    f32 life = lifeComp->life;
    f32 maxLife = tunable.maxLife;
    if (life > maxLife)
        return;
    if (tunable.capByPending) {
        if ((maxLife - life) + PendingLife(pending) > maxLife)
            return;
    }

    UnkDropKind_7c5544** kinds = drops->kinds;
    f32 lowLife = tunable.lowLife;
    bool lowCovered = tunable.onlyLifeWhenLow && life <= lowLife &&
                      !((maxLife - life) - PendingLife(pending) > 0.0f);
    if (!lowCovered && !(life > lowLife)) {
        kinds[2]->weight = 0.0f;
        kinds[3]->weight = 0.0f;
        kinds[4]->weight = 0.0f;
        kinds[5]->weight = 0.0f;
    } else {
        f32 w0 = kinds[0]->weight;
        f32 lifeWeight = w0 + kinds[1]->weight;
        f32 otherWeight = kinds[2]->weight + kinds[3]->weight + kinds[4]->weight + kinds[5]->weight;
        f32 total = lifeWeight + otherWeight;
        if (total > 0.0f) {
            f32 lifeShare = lifeWeight / total;
            if (lifeShare > 0.0f) {
                f32 scale = 0.75f / lifeShare;
                kinds[0]->weight = w0 * scale;
                kinds[1]->weight = scale * kinds[1]->weight;
            }
            f32 otherShare = otherWeight / total;
            if (otherShare > 0.0f) {
                f32 scale = 0.25f / otherShare;
                kinds[2]->weight = scale * kinds[2]->weight;
                kinds[3]->weight = scale * kinds[3]->weight;
                kinds[4]->weight = scale * kinds[4]->weight;
                kinds[5]->weight = scale * kinds[5]->weight;
            }
        }
    }

    f32 lifeW = kinds[0]->weight;
    f32 bigW = kinds[1]->weight;
    f32 sum = lifeW + bigW;
    f32 lifeShare = lifeW / sum;
    f32 bigShare = bigW / sum;
    if (lifeShare > 0.0f)
        kinds[0]->weight = lifeW * (0.34f / lifeShare);
    if (bigShare > 0.0f)
        kinds[1]->weight = (0.66f / bigShare) * kinds[1]->weight;
}
