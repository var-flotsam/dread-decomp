// Unit 2702 (CAIComponent): on states 2 and 4 keeps, in the word and the position at +0x14678, the id of the path
// record the owner's navigation is on and where the owner is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIComponent.h"
#include "game/UnkKind.h"
#include "game/UnkSource.h"
#include "types.h"

struct UnkPathItem_l110fcc {
    u8 pad_0x0[0xac];
    u32 id;  // 0xac
};

struct UnkPathEntry_l110fcc {
    u8 pad_0x0[0x10];
    UnkKind* kind;  // 0x10
};

// The path record: its entry says which of the typed pointers is the one in use.
struct UnkPathRecord_l110fcc {
    UnkPathEntry_l110fcc* entry;  // 0x0
    u8 pad_0x8[8];
    UnkPathItem_l110fcc* item2;  // 0x10
    u8 pad_0x18[8];
    UnkPathItem_l110fcc* item4;  // 0x20

    bool IsKind(s32 kind) const { return entry && entry->kind && entry->kind->field_0x10 == kind; }
};

struct UnkOwner_l110fcc {
    u8 pad_0x0[0x1f0];
    UnkSource* source;  // 0x1f0
    u8 pad_0x1f8[0xa0];
    UnkNavigation* navigation;  // 0x298
};

static inline void Keep(UnkCopy& out, const UnkPathItem_l110fcc* item, const UnkSource* source) {
    out.field_0x0 = item->id;
    u64 low = source->field_0x40;
    u32 high = source->field_0x48;
    out.field_0x4 = low;
    out.field_0xc = high;
}

void fn_7101110fcc(UnkAIComponent* self, u32 state) {
    if (state != 4 && state != 2)
        return;
    UnkOwner_l110fcc* owner = reinterpret_cast<UnkOwner_l110fcc*>(self->field_0x30);
    UnkNavigation* navigation = owner->navigation;
    UnkSource* source = owner->source;
    if (!navigation || !source)
        return;
    UnkPathRecord_l110fcc* record = static_cast<UnkPathRecord_l110fcc*>(navigation->field_0xb0);
    if (record->IsKind(2) && record->item2)
        Keep(self->field_0x14678, record->item2, source);
    else if (record->IsKind(4) && record->item4)
        Keep(self->field_0x14678, record->item4, source);
}
