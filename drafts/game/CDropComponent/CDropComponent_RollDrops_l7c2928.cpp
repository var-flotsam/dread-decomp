// CDropComponent (unit 1223): rolls the counts of each drop kind from a range, then raises the life drops
// when the actor's life is low. Names and layouts are placeholders.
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

// The drop component's tunable (g_unk_717271b668): the low-life threshold.
struct UnkDropTunable_7c2928 : UnkTunable {
    u8 pad_0x8[0x28];
    f32 field_0x30;  // 0x30
    f32 lowLife;     // 0x34
};

static inline s32 RoundAway(f32 x) {
    return static_cast<s32>(x > 0.0f ? __builtin_ceilf(x) : __builtin_floorf(x));
}

static inline u32 RollIn(s32 min, s32 count) {
    return (rand() & 0x7fff) % count + min;
}

void fn_71007c2928(UnkActor* actor, const UnkDropRange_7c2928* range, UnkDropCounts_7c2928* counts) {
    s32 min = range->min;
    s32 max = range->max;
    if (min < 0 || max < 0)
        min = max = range->fixed;
    s32 end = max + 1;
    s32 count = end - min;
    if (end == min) {
        counts->life = min;
        counts->lifeBig = min;
        counts->field_0x8 = min;
        counts->field_0xc = min;
        counts->field_0x10 = min;
        counts->field_0x14 = min;
    } else {
        counts->life = RollIn(min, count);
        counts->lifeBig = RollIn(min, count);
        counts->field_0x8 = RollIn(min, count);
        counts->field_0xc = RollIn(min, count);
        counts->field_0x10 = RollIn(min, count);
        counts->field_0x14 = RollIn(min, count);
    }
    counts->field_0x18 = 0;
    counts->field_0x20 = 0;
    counts->field_0x28 = 0;

    UnkActor* owner = fn_7100d7c990(actor);
    if (!owner)
        return;
    UnkLifeComponent_7c2928* lifeComp = static_cast<UnkLifeComponent_7c2928*>(owner->field_0x1b8);
    if (!lifeComp)
        return;
    const UnkDropTunable_7c2928& tunable = reinterpret_cast<const UnkDropTunable_7c2928&>(g_unk_717271b668);
    f32 life = lifeComp->life;
    if (!(life <= tunable.lowLife))
        return;
    f32 missing = tunable.field_0x30 - life;
    u32 lifeNeeded = RoundAway(missing / g_unk_71727c10c8.fLifeAmount);
    u32 lifeBigNeeded = RoundAway(missing / g_unk_71727c10c8.fLifeBigAmount);
    counts->life = counts->life > lifeNeeded ? counts->life : lifeNeeded;
    counts->lifeBig = counts->lifeBig > lifeBigNeeded ? counts->lifeBig : lifeBigNeeded;
}
