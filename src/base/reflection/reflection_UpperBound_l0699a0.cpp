// Unit 42: returns the slot of the first object whose key is above a value, using the list's sorted
// key table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWalkList.h"
#include <algorithm>

inline u32 UpperKeyIndex(const UnkWalkKeys& keys, const f32& key) {
    return std::upper_bound(keys.begin(), keys.end(), key) - keys.begin();
}

UnkWalkObject_ovb0274** fn_71000699a0(UnkWalkList_ovb0274* list, f32 key) {
    if (list->keys.count == 0) {
        return list->data;
    }
    const u32 index = UpperKeyIndex(list->keys, key);
    return list->data + index;
}
