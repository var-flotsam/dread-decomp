// Makes sure the array of the pool entry with the given 16-bit id (when it is not 0xffff) has
// room for `count` elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObjectTracker.h"
#include "types.h"

struct UnkPool;

// 0xffff stands for no entry.
static inline bool IsPoolIndex_l2b199c(u16 index) {
    return index != 0xffff;
}

void fn_71002b199c(UnkPool* pool, u32 id, u32 count) {
    if (!IsPoolIndex_l2b199c(id))
        return;
    auto* lists = reinterpret_cast<base::global::CRntVector<UnkOwnedList>*>(pool);
    reinterpret_cast<UnkTrackedObjectList*>(GrowOwnedListArrayAndGetListAt(lists, (u16)id))->Reserve(count);
}
