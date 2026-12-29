// What fn_710002fb70 reports for the part at +0xb0 of the object of the track whose name hash is
// `key`, or false when there is no such entry or object; the lookup is fn_7101177cac's
// (src/game/CAnimationComponent/fn_710117af10.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU39.h"
#include "game/UnkNodeTrack_l2d2cac.h"
#include "types.h"

bool fn_7101179c3c(UnkAnimationComponent* self, u64 key) {
    UnkTrackSet* set = self->field_0x40;
    UnkTrackEntry** it = set->field_0xc8.Find(key);
    if (it == set->field_0xc8.End())
        return false;
    UnkTrackEntry* entry = *it;
    if (entry && entry->field_0x70)
        return fn_710002fb70(&reinterpret_cast<UnkNodeTrack_l2d2cac*>(entry->field_0x70)->timer);
    return false;
}
