// Unit 42: returns the slot of the first object whose key is not below a value, using the list's sorted
// key table.
// The index is worked out in a local before list->data is read, so that the load stays below the empty test.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkList.h"
#include <algorithm>

inline u32 LowerKeyIndex(const UnkWalkKeys& keys, const f32& key) {
    return std::lower_bound(keys.begin(), keys.end(), key) - keys.begin();
}

UnkWalkObject_ovb0274** fn_710006993c(UnkWalkList_ovb0274* list, f32 key) {
    if (list->keys.count == 0) {
        return list->data;
    }
    const u32 index = LowerKeyIndex(list->keys, key);
    return list->data + index;
}
