// Unit 2605 of tools/tu_map.py: the entry kept under a string id in a dictionary, added when there is none:
// a new entry is built, moved into the dictionary and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2604.h"
#include "types.h"

using base::global::CStrId;

struct UnkTU2604Named;
struct UnkTU2604SoundData;
void fn_7100f90d5c(UnkTU2604Named*);
void fn_7100f8e1ac(UnkTU2604SoundData*, UnkTU2604SoundData*);

// The 0x78-byte value the dictionary keeps under a name (unit 2604's object); built, moved and destroyed
// by unit 2604's functions.
struct UnkNamedEntry_lf94ae4 {
    base::global::StringPoolEntry* name;  // 0x0, a string id
    u8 pad_0x8[0x70];

    UnkNamedEntry_lf94ae4() { fn_7100f90d5c(reinterpret_cast<UnkTU2604Named*>(this)); }
    UnkNamedEntry_lf94ae4(UnkNamedEntry_lf94ae4&& other) {
        fn_7100f8e1ac(reinterpret_cast<UnkTU2604SoundData*>(this), reinterpret_cast<UnkTU2604SoundData*>(&other));
    }
    ~UnkNamedEntry_lf94ae4() { fn_7100f8da4c(this); }

    base::UnkStrIdMember& Name() { return reinterpret_cast<base::UnkStrIdMember&>(name); }
};
static_assert(sizeof(UnkNamedEntry_lf94ae4) == 0x78);

using UnkEntryMap_lf94ae4 = base::global::CRntDictionary<CStrId, UnkNamedEntry_lf94ae4>;

// Names the entry after a copy of the id.
static void SetName(UnkNamedEntry_lf94ae4& entry, CStrId id) {
    entry.Name() = reinterpret_cast<const base::UnkStrIdMember&>(id);
}

UnkNamedEntry_lf94ae4& fn_7100f94ae4(UnkEntryMap_lf94ae4* map, const CStrId& key) {
    if (map->Find(key))
        return map->FindNode(key)->value;
    UnkNamedEntry_lf94ae4& entry = map->Insert(key, UnkNamedEntry_lf94ae4())->value;
    SetName(entry, key);
    return entry;
}
