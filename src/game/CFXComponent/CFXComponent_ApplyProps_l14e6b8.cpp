// CFXComponent's unit: for every active named effect, reads its two flags from the effect's property bag
// (when it has one), restarts it and switches it on only when both flags are set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a098b0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172a098b8;

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l14e6b8(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the bool named `id` from the bag into `out`, when the bag has one.
static inline void ReadBool_l14e6b8(PropertyBag& bag, const CStrId& id, bool* out) {
    PropertyRecord* it = FindRecord_l14e6b8(bag, id);
    if (it != &bag.records.data[bag.records.count] && it->kind == 'b') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 1);
    }
}

struct UnkFXPropEffect {
    void** vtable;
};

struct UnkFXPropSource {
    u8 pad_0x0[0x8];
    PropertyBag* bag;  // 0x8
};

struct UnkFXPropEntry {
    UnkFXPropEffect* effect;
    u8 pad_0x8;
    bool active;  // 0x9
    u8 pad_0xa[0x6];
    UnkFXPropSource* props;  // 0x10
    u8 pad_0x18[0x8];
};

struct UnkFXPropComponent {
    u8 pad_0x0[0x50];
    UnkFXPropEntry* values;  // 0x50
    void* names;  // 0x58
    u32 count;  // 0x60
};

struct UnkFXComponent_b0052;

static inline void Restart(UnkFXPropEffect* effect) {
    reinterpret_cast<void (*)(UnkFXPropEffect*)>(effect->vtable[0x118 / 8])(effect);
}

static inline void SetOn(UnkFXPropEffect* effect, bool on) {
    reinterpret_cast<void (*)(UnkFXPropEffect*, bool)>(effect->vtable[0x40 / 8])(effect, on);
}

void fn_710114e6b8(UnkFXComponent_b0052* component) {
    UnkFXPropComponent* self = reinterpret_cast<UnkFXPropComponent*>(component);
    for (UnkFXPropEntry* entry = self->values; entry != &self->values[self->count]; ++entry) {
        if (!entry->active)
            continue;
        bool visible = false;
        bool enabled = true;
        if (entry->props) {
            PropertyBag& bag = *entry->props->bag;
            ReadBool_l14e6b8(bag, g_unk_7172a098b0, &visible);
            ReadBool_l14e6b8(bag, g_unk_7172a098b8, &enabled);
        }
        Restart(entry->effect);
        SetOn(entry->effect, visible && enabled);
    }
}
