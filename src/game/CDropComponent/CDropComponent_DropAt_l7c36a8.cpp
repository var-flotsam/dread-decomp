// CDropComponent (unit 1223): rolls the drop counts, then drops the items one try each at the given place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/global/CRntVector.h"
#include "game/CDropComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/SDropProbabilities.h"
#include "game/UnkActor.h"
#include "game/UnkTU2562.h"
#include "types.h"

struct UnkDropArea_7c21e8;
struct UnkDropComp3_ovb0096;
struct UnkDropPart_7c21e8;
struct UnkDropPart_7c36a8;
struct UnkDropRange_7c2928;
struct UnkDropCounts_7c2928;
struct UnkDropVec3_b44a2;

struct UnkDropAI_7c36a8 {
    u8 pad_0x0[0x14698];
    bool field_0x14698;
};

struct UnkDropLife_7c36a8 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

struct UnkDropComp_7c36a8 {
    u8 pad_0x0[0x20];
    bool enabled;  // 0x20
    u8 pad_0x21[0xf];
    UnkActor* owner;  // 0x30
};

struct UnkDropCounts_7c36a8 {
    u32 rolled[6];
    s32 dropped[6];
};

struct UnkDropArea_7c36a8 {
    u8 field_0x0[0x20];
};

struct UnkDropManager_7c36a8 {
    u8 pad_0x0[0x7848];
    u8 field_0x7848;
};

void fn_71007c3874(UnkDropComp3_ovb0096* self, const UnkDropVec3_b44a2* pos, void* type, void* params, u32* slots,
                   void* extra);

static inline UnkDropManager_7c36a8* DropManager_l7c36a8() {
    void* instance = g_unk_71726eb3e8;
    if (!instance) {
        instance = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(instance);
        g_unk_71726eb3e8 = instance;
    }
    return static_cast<UnkDropManager_7c36a8*>(instance);
}

static inline f32 RandomUnit_l7c36a8() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l7c36a8(const f32& min, const f32& max) {
    return RandomUnit_l7c36a8() * (max - min) + min;
}

// Whether this try drops nothing: only while the owner's life is high and the chance roll says so.
static inline bool SkipsTry_l7c36a8(UnkDropComp_7c36a8* self, const SDropProbabilities* part,
                            const UnkDropCounts_7c36a8& counts, s32 count, s32 i) {
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkDropLife_7c36a8* life = target ? static_cast<UnkDropLife_7c36a8*>(target->field_0x1b8) : nullptr;
    if (life && life->life <= g_tunable_drop_component.fLowHealthRuleMaxLife)
        return false;
    s32 left = -count;
    for (s32 k = 0; k < 6; k++)
        left -= counts.dropped[k];
    left += part->iMinNumOfDroppedItems;
    if (i + left >= 0)
        return false;
    f32 roll = RandomRange_l7c36a8(0.0f, 1.0f);
    return part->fNothingProbability >= roll;
}

void fn_71007c36a8(UnkDropComp_7c36a8* self, const UnkDropVec3_b44a2* pos, UnkDropPart_7c36a8* part_) {
    SDropProbabilities* part = reinterpret_cast<SDropProbabilities*>(part_);
    if (g_tunable_drop_component.bForceNoDrop)
        return;
    UnkDropAI_7c36a8* ai = static_cast<UnkDropAI_7c36a8*>(self->owner->field_0x240);
    if (ai && ai->field_0x14698)
        return;
    if (!self->enabled)
        return;

    UnkDropCounts_7c36a8 counts = {};
    fn_71007c2928(self->owner, reinterpret_cast<const UnkDropRange_7c2928*>(part),
                  reinterpret_cast<UnkDropCounts_7c2928*>(&counts));
    UnkDropArea_7c36a8 area;
    fn_71007c2ac8(self->owner, reinterpret_cast<UnkDropPart_7c21e8*>(part), reinterpret_cast<UnkDropArea_7c21e8*>(&area));

    for (s32 i = 0; part->iMaxNumOfDroppedItems > i; i++) {
        if (SkipsTry_l7c36a8(self, part, counts, part->iMaxNumOfDroppedItems, i))
            continue;
        fn_71007c3874(reinterpret_cast<UnkDropComp3_ovb0096*>(self->owner), pos, &DropManager_l7c36a8()->field_0x7848, part,
                      reinterpret_cast<u32*>(&area), &counts);
    }
}
