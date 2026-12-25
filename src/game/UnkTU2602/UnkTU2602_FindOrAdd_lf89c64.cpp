// Unit 2602 of tools/tu_map.py: the entry kept under a string id in a dictionary, added when there is none:
// a new entry is built, moved into the dictionary and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkIdMap_b0213.h"
#include "game/UnkTU2602.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

struct UnkNamedSlots_lf89e44;

// The 0x50-byte value the dictionary keeps under a name: a string id and a slots layout, built, moved and
// destroyed out of line.
struct UnkNamedSlotsEntry_lf89c64 {
    base::global::StringPoolEntry* name;  // 0x0, a string id
    u8 pad_0x8[0x48];

    UnkNamedSlotsEntry_lf89c64() { fn_7100f89e44(reinterpret_cast<UnkNamedSlots_lf89e44*>(this)); }
    UnkNamedSlotsEntry_lf89c64(UnkNamedSlotsEntry_lf89c64&& other) {
        fn_7100fee558(reinterpret_cast<UnkNamedMap_b0213*>(this), reinterpret_cast<UnkNamedMap_b0213*>(&other));
    }
    ~UnkNamedSlotsEntry_lf89c64() { fn_7100fee034(this); }

    base::UnkStrIdMember& Name() { return reinterpret_cast<base::UnkStrIdMember&>(name); }
};
static_assert(sizeof(UnkNamedSlotsEntry_lf89c64) == 0x50);

using UnkSlotsMap_lf89c64 = base::global::CRntDictionary<CStrId, UnkNamedSlotsEntry_lf89c64>;

// The object holding the entries by name.
struct UnkSlotsOwner_lf89c64 {
    u8 pad_0x0[0x48];
    UnkSlotsMap_lf89c64 entries;  // 0x48
};

UnkNamedSlotsEntry_lf89c64& fn_7100f89c64(UnkSlotsOwner_lf89c64* self, const CStrId& key) {
    UnkSlotsMap_lf89c64& map = self->entries;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkNamedSlotsEntry_lf89c64& entry = map.Insert(key, UnkNamedSlotsEntry_lf89c64())->value;
    entry.Name() = reinterpret_cast<const base::UnkStrIdMember&>(key);
    return entry;
}
