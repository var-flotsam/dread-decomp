// CAIAimAction unit: picks the entry the action plays from its table by a fixed id, or by a second id when the
// owner's properties have "Recoil" set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CStrId;

struct UnkIdHash_lb8f764 {
    u8 pad_0x0[0x30];
    u64 hash;
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_lb8f764(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = reinterpret_cast<UnkIdHash_lb8f764*>(id.data)->hash;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

struct UnkFrameEntry_lb8f764 {
    u8 pad_0x0[0x120];
};

// Entries by their id's key: the entries and the keys in two arrays.
struct UnkFrameTable_lb8f764 {
    u8 pad_0x0[0x80];
    UnkFrameEntry_lb8f764* entries;
    u64* keys;
    u32 count;

    UnkFrameEntry_lb8f764* Find(const CStrId& id) {
        const u64 key = reinterpret_cast<UnkIdHash_lb8f764*>(id.data)->hash;
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &entries[i];
        }
        return &entries[count];
    }
    // The entry named `id`, or null.
    UnkFrameEntry_lb8f764* Get(const CStrId& id) {
        UnkFrameEntry_lb8f764* entry = Find(id);
        return entry == &entries[count] ? nullptr : entry;
    }
};
static_assert(__builtin_offsetof(UnkFrameTable_lb8f764, count) == 0x90, "layout");

struct UnkPropOwner_lb8f764 {
    u8 pad_0x0[0x80];
    PropertyBag props;
};

struct UnkActionOwner_lb8f764 {
    u8 pad_0x0[0x220];
    UnkPropOwner_lb8f764* properties;
};

struct UnkAimAction_lb8f764 {
    u8 pad_0x0[0x10];
    UnkFrameTable_lb8f764* frames;
    UnkActionOwner_lb8f764* owner;
};

struct UnkAimFrames_lb8f764 {
    u8 pad_0x0[0x10];
    UnkFrameEntry_lb8f764* entry;
};

void fn_7100b8f764(UnkAimAction_lb8f764* self, UnkAimFrames_lb8f764* out) {
    static CStrId s_recoil("Recoil", true);
    bool recoil = false;
    PropertyBag& props = self->owner->properties->props;
    PropertyRecord* value = FindRecord_lb8f764(props, s_recoil);
    if (value != &props.records.data[props.records.count] && value->kind == 'b') {
        CRntFile_Seek(&props.stream, value->position, 0);
        fn_710007c70c(&props.stream, &recoil, 1);
    }
    out->entry = self->frames->Get(GameManagerIdTable().field_0xd88);
    if (recoil && self->frames->count != 0) {
        if (UnkFrameEntry_lb8f764* entry = self->frames->Get(GameManagerIdTable().field_0x1d48))
            out->entry = entry;
    }
}
