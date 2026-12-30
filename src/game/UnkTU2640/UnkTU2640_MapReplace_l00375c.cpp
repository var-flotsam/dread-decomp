// Unit 2640: move-assigns `value` into the record stored under a key in a hash map keyed by string ids
// (hashed by the two words at +0x30 of the id's string).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkIdArrayPair_7101002f24.h"

using base::global::CStrId;

struct UnkMapKey;
struct UnkIdArray78Entry_l002f24;
struct UnkIdArray78Map_l00375c;

// The move setter of the collection type whose copy setter is fn_710100363c.
void fn_710100375c(UnkIdArray78Map_l00375c* map, UnkMapKey* const* key, UnkIdArray78Entry_l002f24&& value) {
    auto* self = reinterpret_cast<base::global::CRntDictionary<CStrId, UnkIdArrayPair_7101002f24>*>(map);
    if (UnkIdArrayPair_7101002f24* found = self->Find(*reinterpret_cast<const CStrId*>(key)))
        *found = reinterpret_cast<UnkIdArrayPair_7101002f24&&>(value);
}
