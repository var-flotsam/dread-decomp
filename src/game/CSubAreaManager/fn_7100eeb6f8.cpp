// From CSubAreaManager's unit: the 0x188-byte record (in the array at +0x860, count at +0x868) whose
// first word is the given key, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSubAreaMgr_b190.h"
#include "types.h"

UnkSubArea* CSubAreaManager_FindRecordByKey(UnkSubAreaMgr_b190* self, const u64* key) {
    for (UnkSubArea *it = self->field_0x860.data, *end = it + self->field_0x860.count; it != end; ++it)
        if (reinterpret_cast<const u64&>(it->field_0x0) == *key)
            return it;
    return nullptr;
}
