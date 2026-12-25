// sound::CMusicManager::CTunableMusicManager's unit: the entry kept under a string id in the manager's
// dictionary, added when there is none: a new entry is built, moved in and named after the id.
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

// The 0x50-byte value the dictionary keeps under a name, built, moved and destroyed out of line.
struct UnkTunableEntry_lfdcd48 {
    base::global::StringPoolEntry* name;  // 0x0, a string id
    u8 pad_0x8[0x48];

    UnkTunableEntry_lfdcd48() { fn_7100f89e44(reinterpret_cast<UnkNamedSlots_lf89e44*>(this)); }
    UnkTunableEntry_lfdcd48(UnkTunableEntry_lfdcd48&& other) {
        fn_7100fee558(reinterpret_cast<UnkNamedMap_b0213*>(this), reinterpret_cast<UnkNamedMap_b0213*>(&other));
    }
    ~UnkTunableEntry_lfdcd48() { fn_7100fee034(this); }

    base::UnkStrIdMember& Name() { return reinterpret_cast<base::UnkStrIdMember&>(name); }
};
static_assert(sizeof(UnkTunableEntry_lfdcd48) == 0x50);

using UnkTunableMap_lfdcd48 = base::global::CRntDictionary<CStrId, UnkTunableEntry_lfdcd48>;

struct UnkTunableOwner_lfdcd48 {
    u8 pad_0x0[0x208];
    UnkTunableMap_lfdcd48 entries;  // 0x208
};

UnkTunableEntry_lfdcd48& fn_7100fdcd48(UnkTunableOwner_lfdcd48* self, const CStrId& key) {
    UnkTunableMap_lfdcd48& map = self->entries;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkTunableEntry_lfdcd48& entry = map.Insert(key, UnkTunableEntry_lfdcd48())->value;
    entry.Name() = reinterpret_cast<const base::UnkStrIdMember&>(key);
    return entry;
}
