// sound::CMusicManager::CTunableMusicManager's unit: the entry kept under a string id in the manager's
// dictionary, added when there is none: a new entry is built, moved in and named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkIdMap_7100fee558.h"
#include "types.h"

using base::global::CStrId;

using UnkTunableMap_lfdcd48 = base::global::CRntDictionary<CStrId, UnkIdMap_7100fee558>;

struct UnkTunableOwner_lfdcd48 {
    u8 pad_0x0[0x208];
    UnkTunableMap_lfdcd48 entries;  // 0x208
};

UnkIdMap_7100fee558& fn_7100fdcd48(UnkTunableOwner_lfdcd48* self, const CStrId& key) {
    UnkTunableMap_lfdcd48& map = self->entries;
    if (map.Find(key))
        return map.FindNode(key)->value;
    UnkIdMap_7100fee558& entry = map.Insert(key, UnkIdMap_7100fee558())->value;
    entry.Id() = reinterpret_cast<const base::UnkStrIdMember&>(key);
    return entry;
}
