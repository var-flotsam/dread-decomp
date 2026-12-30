// Unit 2602 of tools/tu_map.py: the entry kept under a string id in a dictionary, added when there is none:
// a new entry is built, moved into the dictionary and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkIdMap_7100fee558.h"
#include "types.h"

using base::global::CStrId;

using UnkSlotsMap_lf89c64 = base::global::CRntDictionary<CStrId, UnkIdMap_7100fee558>;

// The object holding the entries by name.
struct UnkSlotsOwner_lf89c64 {
    u8 pad_0x0[0x48];
    UnkSlotsMap_lf89c64 entries;  // 0x48
};

UnkIdMap_7100fee558& fn_7100f89c64(UnkSlotsOwner_lf89c64* self, const CStrId& key) {
    UnkSlotsMap_lf89c64& map = self->entries;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkIdMap_7100fee558& entry = map.Insert(key, UnkIdMap_7100fee558())->value;
    entry.Id() = reinterpret_cast<const base::UnkStrIdMember&>(key);
    return entry;
}
