// Copy assignment (returns this) of a record: the string id at 0x8 is assigned and the plain
// fields at 0x10..0x33 are copied (an assignment to itself changes nothing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/animtree/UnkSamusLegsBoneControlDef_71002e9464.h"

struct UnkRecord_71002e9464;

UnkRecord_71002e9464* fn_71002e9464(UnkRecord_71002e9464* self, const UnkRecord_71002e9464* other) {
    *reinterpret_cast<UnkSamusLegsBoneControlDef_71002e9464*>(self) =
        *reinterpret_cast<const UnkSamusLegsBoneControlDef_71002e9464*>(other);
    return self;
}
