// Unit 39: removes the node holding a given string id from a keyed list, releases its id, frees it and tells
// the callbacks when the list becomes empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"
#include "game/UnkTimedIdList_710002fb80.h"

using base::global::CStrId;

void fn_710002ffb4(UnkGuiKeyList* keys, CStrId* key) {
    UnkTimedIdList_710002fb80* self = reinterpret_cast<UnkTimedIdList_710002fb80*>(keys);
    u32 old_count = self->count;
    for (UnkTimedIdIterator_710002fb80 it = self->begin(); it != self->end(); ++it) {
        if (it->id.data == key->data) {
            self->Erase(it);
            break;
        }
    }
    bool was_filled = old_count != 0;
    bool filled = self->count != 0;
    if (was_filled != filled)
        fn_71000303c0(&self->field_0x30, &filled);
}
