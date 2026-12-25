// Passes a flag (and true) to the object of the track whose name hash is `key` (fn_710070d874), if
// there is such an entry with an object; the lookup is fn_7101177cac's
// (src/game/CAnimationComponent/fn_710117af10.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"
#include "types.h"

struct UnkTrackObject_71011781f4;

void fn_71011781f4(UnkAnimationComponent* self, u64 key, bool flag) {
    UnkTrackSet* set = self->field_0x40;
    UnkTrackEntry** it = set->field_0xc8.Find(key);
    if (it == set->field_0xc8.End())
        return;
    UnkTrackEntry* entry = *it;
    if (entry && entry->field_0x70)
        fn_710070d874(reinterpret_cast<UnkTrackObject_71011781f4*>(entry->field_0x70), flag, true);
}
