// CAIAimAngToFrameAction's unit (tools/tu_map.py unit 1733): picks the entry the action plays from the action's
// table by one id, or by a second id when the owner's "Recoil" property is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

struct UnkFrameEntry_lb90740 {
    u8 pad_0x0[0x120];
};

// Entries by the key of their id: the entries and their keys in two arrays.
struct UnkFrameTable_lb90740 {
    u8 pad_0x0[0x80];
    UnkFrameEntry_lb90740* entries;  // 0x80
    u64* keys;                       // 0x88
    u32 count;                       // 0x90

    UnkFrameEntry_lb90740* Find(const CStrId& id) {
        const u64 key = id.data->Key();
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &entries[i];
        }
        return &entries[count];
    }
    // The entry named `id`, or null.
    UnkFrameEntry_lb90740* Get(const CStrId& id) {
        UnkFrameEntry_lb90740* entry = Find(id);
        return entry == &entries[count] ? nullptr : entry;
    }
};

struct UnkPropOwner_lb90740 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkAimOwner_lb90740 {
    u8 pad_0x0[0x220];
    UnkPropOwner_lb90740* props;  // 0x220
};

struct UnkAimAngToFrame_lb90740 {
    u8 pad_0x0[0x10];
    UnkFrameTable_lb90740* frames;  // 0x10
    UnkAimOwner_lb90740* owner;     // 0x18
};

struct UnkAimFrames_lb90740 {
    u8 pad_0x0[0x10];
    UnkFrameEntry_lb90740* entry;  // 0x10
};

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_lb90740(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

void fn_7100b90740(UnkAimAngToFrame_lb90740* self, UnkAimFrames_lb90740* out) {
    static CStrId s_recoil("Recoil", true);
    bool recoil = false;
    PropertyBag& bag = self->owner->props->bag;
    PropertyRecord* it = FindRecord_lb90740(bag, s_recoil.data->Key());
    if (it != &bag.records.data[bag.records.count] && it->kind == 'b') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &recoil, 1);
    }
    out->entry = self->frames->Get(GameManagerIdTable().field_0xd88);
    if (recoil && self->frames->count != 0) {
        if (UnkFrameEntry_lb90740* entry = self->frames->Get(GameManagerIdTable().field_0x1d48))
            out->entry = entry;
    }
}
