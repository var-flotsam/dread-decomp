// CModelUpdaterComponent's unit (tools/tu_map.py unit 2719): when the owner's component is a
// CCharClassComponent, loads the model of each of its entries of one kind, with the two strings the
// entry's value bag holds (fn_7101171a08).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "../../../src/game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "reflected/CCharClassComponent.h"
#include "types.h"

using base::global::CStrId;

using UnkModelString_l1715d0 = UnkBufferString<0x80, g_unk_7101a1b750>;

struct UnkModelEntry_l1715d0 {
    CStrId kind;
    PropertyBag* values;
    u8 pad_0x10[0x88];
};

struct UnkCharClassComponent_l1715d0 {
    virtual const base::reflection::CClass* vf_0x0() const;
    u8 pad_0x8[0x28];
    UnkModelEntry_l1715d0* entries;  // 0x30
    s32 count;                       // 0x38
};

struct UnkModelUpdater_l1715d0 {
    u8 pad_0x0[0x10];
    UnkCharClassComponent_l1715d0* component;  // 0x10
};

static inline UnkIter<PropertyRecord> Begin_l1715d0(PropertyBag& bag) {
    return UnkIter<PropertyRecord>{bag.records.data};
}

static inline UnkIter<PropertyRecord> End_l1715d0(PropertyBag& bag) {
    return UnkIter<PropertyRecord>{&bag.records.data[bag.records.count]};
}

// The first record of the range with the name key `key`, or `last` when there is none.
static inline UnkIter<PropertyRecord> Find_l1715d0(UnkIter<PropertyRecord> first, UnkIter<PropertyRecord> last, u64 key) {
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; });
}

static inline bool HasValue_l1715d0(PropertyBag* bag, const CStrId& name) {
    UnkIter<PropertyRecord> end = End_l1715d0(*bag);
    return Find_l1715d0(Begin_l1715d0(*bag), end, name.data->Key()) != end;
}

static inline bool ReadText_l1715d0(PropertyBag* bag, const CStrId& name, UnkModelString_l1715d0* out) {
    UnkIter<PropertyRecord> record = Find_l1715d0(Begin_l1715d0(*bag), End_l1715d0(*bag), name.data->Key());
    if (record == End_l1715d0(*bag) || record.p->kind != 's')
        return false;
    CRntFile_Seek(&bag->stream, record.p->position, 0);
    char text[0x100];
    fn_710007ca94(&bag->stream, text);
    CRntString_AssignCString(out->Str(), text);
    return true;
}

bool fn_71011715d0(UnkModelUpdater_l1715d0* self) {
    UnkCharClassComponent_l1715d0* component = self->component;
    bool loaded = true;
    if (component && fn_710009d50c(component->vf_0x0(), CCharClassComponent::refl_GetClass())) {
        s32 count = component->count;
        for (s32 i = 0; i < count; ++i) {
            UnkModelEntry_l1715d0& entry = component->entries[i];
            if (!(entry.kind == GameManagerIdTable().field_0x1668))
                continue;
            UnkModelString_l1715d0 path;
            UnkModelString_l1715d0 extra;
            PropertyBag* values = entry.values;
            ReadText_l1715d0(values, GameManagerIdTable().field_0x1b60, &path);
            if (HasValue_l1715d0(values, GameManagerIdTable().field_0x1b68))
                ReadText_l1715d0(values, GameManagerIdTable().field_0x1b68, &extra);
            loaded = fn_7101171a08(reinterpret_cast<UnkModelUpdater_ovb0032*>(self), path.Str(), extra.Str());
        }
    }
    return loaded;
}
