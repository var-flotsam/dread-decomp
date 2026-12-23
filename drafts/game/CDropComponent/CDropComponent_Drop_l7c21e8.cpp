// CDropComponent (unit 1223): rolls the drop counts, then drops the items one try each, named from the
// optional list in turn until the list is used up. Names and layouts are placeholders.
#include <stdlib.h>
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CDropComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2562.h"
#include "types.h"

struct UnkDropRange_7c2928;
struct UnkDropCounts_7c2928;

struct UnkDropAI_7c21e8 {
    u8 pad_0x0[0x14698];
    bool field_0x14698;
};

struct UnkDropLife_7c21e8 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
};

struct UnkDropComp_7c21e8 {
    u8 pad_0x0[0x20];
    bool enabled;  // 0x20
    u8 pad_0x21[0xf];
    UnkActor* owner;  // 0x30
};

struct UnkDropPart_7c21e8 {
    s32 total;  // 0x0
    s32 count;  // 0x4
    u8 pad_0x8[0x8];
    f32 chance;  // 0x10
};

struct UnkDropCounts_7c21e8 {
    u32 rolled[6];
    s32 dropped[6];
};

struct UnkDropArea_7c21e8 {
    u8 field_0x0[0x20];
};

struct UnkDropManager_7c21e8 {
    u8 pad_0x0[0x7848];
    u8 field_0x7848;
};

void fn_71007c2928(UnkActor* actor, const UnkDropRange_7c2928* range, UnkDropCounts_7c2928* counts);
void fn_71007c2ac8(UnkActor* actor, UnkDropPart_7c21e8* part, UnkDropArea_7c21e8* area);
void* fn_71007c34c8(UnkActor* actor, u8* manager, UnkDropPart_7c21e8* part, base::global::CStrId* name,
                    UnkDropArea_7c21e8* area, UnkDropCounts_7c21e8* counts);

static inline UnkDropManager_7c21e8* DropManager() {
    void* instance = g_unk_71726eb3e8;
    if (!instance) {
        instance = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(instance);
        g_unk_71726eb3e8 = instance;
    }
    return static_cast<UnkDropManager_7c21e8*>(instance);
}

inline f32 RandomUnit() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

inline f32 RandomRange(const f32& min, const f32& max) {
    return RandomUnit() * (max - min) + min;
}

// Whether this try drops nothing: only while the owner's life is high and the chance roll says so.
static inline bool SkipsTry(UnkDropComp_7c21e8* self, const UnkDropPart_7c21e8* part,
                            const UnkDropCounts_7c21e8& counts, s32 i) {
    UnkActor* target = fn_7100d7c990(self->owner);
    UnkDropLife_7c21e8* life = target ? static_cast<UnkDropLife_7c21e8*>(target->field_0x1b8) : nullptr;
    if (life && life->life <= g_tunable_drop_component.fLowHealthRuleMaxLife)
        return false;
    s32 left = part->total - part->count;
    for (s32 k = 0; k < 6; k++)
        left -= counts.dropped[k];
    return i + left < 0 && part->chance >= RandomRange(0.0f, 1.0f);
}

// Drops one item, named from the list's next entry if there is a list; false once the list is used up.
static inline bool DropOne(UnkDropComp_7c21e8* self, UnkDropPart_7c21e8* part,
                           base::global::CRntVector<base::global::CStrId>* names, u32& next,
                           UnkDropArea_7c21e8* area, UnkDropCounts_7c21e8* counts) {
    base::global::CStrId name(g_empty_str_id);
    if (names && names->count)
        name = names->data[next];
    bool dropped = fn_71007c34c8(self->owner, &DropManager()->field_0x7848, part, &name, area, counts);
    if (names && dropped && names->count) {
        ++next;
        return next < names->count;
    }
    return true;
}

void fn_71007c21e8(char* self_, char* part_, void* extra) {
    UnkDropComp_7c21e8* self = reinterpret_cast<UnkDropComp_7c21e8*>(self_);
    UnkDropPart_7c21e8* part = reinterpret_cast<UnkDropPart_7c21e8*>(part_);
    auto* names = static_cast<base::global::CRntVector<base::global::CStrId>*>(extra);

    if (g_tunable_drop_component.bForceNoDrop)
        return;
    UnkDropAI_7c21e8* ai = static_cast<UnkDropAI_7c21e8*>(self->owner->field_0x240);
    if (ai && ai->field_0x14698)
        return;
    if (!self->enabled)
        return;

    UnkDropCounts_7c21e8 counts = {};
    fn_71007c2928(self->owner, reinterpret_cast<const UnkDropRange_7c2928*>(part),
                  reinterpret_cast<UnkDropCounts_7c2928*>(&counts));
    UnkDropArea_7c21e8 area;
    fn_71007c2ac8(self->owner, part, &area);

    u32 next = 0;
    for (s32 i = 0; i < part->count; i++) {
        if (SkipsTry(self, part, counts, i))
            continue;
        if (!DropOne(self, part, names, next, &area, &counts))
            return;
    }
}
