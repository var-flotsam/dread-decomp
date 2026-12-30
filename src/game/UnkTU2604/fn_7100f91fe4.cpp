// Unit 2604: inserts an entry into a chained, linked hash map keyed by string id: the key id is copied (its count
// raised), the record's id is moved in and its three fields are copied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkSSound_7100f91fe4.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkTU2604InsRecord;
using UnkTU2604InsMap = base::global::CRntDictionary<CStrId, UnkTU2604InsRecord>;

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void fn_7100f91fe4(UnkTU2604InsMap* map, const CStrId* key, UnkTU2604InsRecord* record) {
    auto* self = reinterpret_cast<base::global::CRntDictionary<CStrId, UnkSSound_7100f91fe4>*>(map);
    self->Insert(*key, reinterpret_cast<UnkSSound_7100f91fe4&&>(*record));
}
