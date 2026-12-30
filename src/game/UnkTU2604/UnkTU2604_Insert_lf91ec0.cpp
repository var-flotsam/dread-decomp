// Unit 2604: inserts an entry into a chained, linked hash map keyed by string id: the key id is copied (its count
// raised), the record's id is copied too and its three fields with it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkSSound_7100f91ec0.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkTU2604InsBRecord;
using UnkTU2604InsBMap = base::global::CRntDictionary<CStrId, UnkTU2604InsBRecord>;

void fn_7100f91ec0(UnkTU2604InsBMap* map, const CStrId* key, const UnkTU2604InsBRecord* record) {
    auto* self = reinterpret_cast<base::global::CRntDictionary<CStrId, UnkSSound_7100f91ec0>*>(map);
    self->Insert(*key, *reinterpret_cast<const UnkSSound_7100f91ec0*>(record));
}
