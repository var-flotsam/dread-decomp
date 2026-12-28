// CDropComponent (unit 1223): rolls the counts of each drop kind from a range, then raises the life drops
// when the actor's life is low.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include <stdlib.h>
#include "game/CDropComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkActor.h"
#include "game/UnkDroppableTunable.h"

// The drop count range: a fixed count, used when either bound is negative.
struct UnkDropRange_7c2928 {
    u8 pad_0x0[0x4];
    s32 fixed;  // 0x4
    s32 min;    // 0x8
    s32 max;    // 0xc
};

// The rolled counts per drop kind.
struct UnkDropCounts_7c2928 {
    u32 life;     // 0x0
    u32 lifeBig;  // 0x4
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
};

// The actor's life component: its current life.
struct UnkLifeComponent_7c2928 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

static inline s32 RoundAway(f32 x) {
    return static_cast<s32>(x > 0.0f ? __builtin_ceilf(x) : __builtin_floorf(x));
}

// A random number from min to max, both included.
static inline s32 RollBetween(s32 min, s32 max) {
    s32 end = max + 1;
    if (end == min)
        return min;
    return (rand() & 0x7fff) % (end - min) + min;
}

void fn_71007c2928(UnkActor* actor, const UnkDropRange_7c2928* range, UnkDropCounts_7c2928* counts) {
    s32 min = range->min;
    s32 max = range->max;
    if (min < 0 || max < 0)
        min = max = range->fixed;
    counts->life = RollBetween(min, max);
    counts->lifeBig = RollBetween(min, max);
    counts->field_0x8 = RollBetween(min, max);
    counts->field_0xc = RollBetween(min, max);
    counts->field_0x10 = RollBetween(min, max);
    counts->field_0x14 = RollBetween(min, max);
    counts->field_0x18 = 0;
    counts->field_0x20 = 0;
    counts->field_0x28 = 0;

    UnkActor* owner = fn_7100d7c990(actor);
    if (!owner)
        return;
    UnkLifeComponent_7c2928* lifeComp = static_cast<UnkLifeComponent_7c2928*>(owner->field_0x1b8);
    if (!lifeComp)
        return;
    const CDropComponent::CTunableDropComponent& tunable = g_tunable_drop_component;
    f32 life = lifeComp->life;
    if (!(life <= tunable.fCriticalHealthRuleMaxLife))
        return;
    f32 missing = tunable.fLowHealthRuleMaxLife - life;
    u32 lifeNeeded = RoundAway(missing / g_tunable_droppable_billboard.fLifeAmount);
    u32 lifeBigNeeded = RoundAway(missing / g_tunable_droppable_billboard.fLifeBigAmount);
    counts->life = counts->life > lifeNeeded ? counts->life : lifeNeeded;
    counts->lifeBig = counts->lifeBig > lifeBigNeeded ? counts->lifeBig : lifeBigNeeded;
}
