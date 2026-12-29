// Unit 2640: move-assigns `value` into the record stored under a key in a hash map keyed by string ids
// (hashed by the two words at +0x30 of the id's string).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkElem78.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

// Takes over the other array's buffer, emptying it (nothing happens on a self-move).
inline void MoveItems_l002f24(UnkElemArray<UnkElem78>& dst, UnkElemArray<UnkElem78>& src) {
    if (&dst != &src) {
        fn_71010017f4(&dst);
        dst.allocator = src.allocator;
        dst.flags = src.flags;
        dst.step = src.step;
        dst.field_0x14 = src.field_0x14;
        dst.count = src.count;
        dst.capacity = src.capacity;
        dst.data = src.data;
        src.data = nullptr;
        src.count = 0;
        src.capacity = 0;
    }
}

// A string id and an array, moved member by member.
struct UnkIdArray78Entry_l002f24 {
    CStrId id;
    UnkElemArray<UnkElem78> items;  // 0x8

    UnkIdArray78Entry_l002f24& operator=(UnkIdArray78Entry_l002f24&& other) {
        id.ReleaseAndTake(other.id);
        MoveItems_l002f24(items, other.items);
        return *this;
    }
};
static_assert(sizeof(UnkIdArray78Entry_l002f24) == 0x30, "UnkIdArray78Entry_l002f24 layout");

struct UnkMapKey;
struct UnkIdArray78Map_l00375c;

// The move setter of the collection type whose copy setter is fn_710100363c.
void fn_710100375c(UnkIdArray78Map_l00375c* map, UnkMapKey* const* key, UnkIdArray78Entry_l002f24&& value) {
    auto* self = reinterpret_cast<base::global::CRntDictionary<CStrId, UnkIdArray78Entry_l002f24>*>(map);
    if (UnkIdArray78Entry_l002f24* found = self->Find(*reinterpret_cast<const CStrId*>(key)))
        *found = static_cast<UnkIdArray78Entry_l002f24&&>(value);
}
