// Unit 39: counts down the timers of a keyed list and removes the entries that run out (a negative time never
// does), telling the callbacks when the list becomes empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU39.h"
#include "game/UnkTimedIdList_710002fb80.h"

void fn_710002fb80(void* list, f32 dt) {
    UnkTimedIdList_710002fb80* self = static_cast<UnkTimedIdList_710002fb80*>(list);
    u32 old_count = self->count;
    UnkTimedIdIterator_710002fb80 it = self->begin();
    while (it != self->end()) {
        if (it->Tick(dt))
            it = self->Erase(it);
        else
            ++it;
    }
    bool was_filled = old_count != 0;
    bool filled = self->count != 0;
    if (was_filled != filled)
        fn_71000303c0(&self->field_0x30, &filled);
}
