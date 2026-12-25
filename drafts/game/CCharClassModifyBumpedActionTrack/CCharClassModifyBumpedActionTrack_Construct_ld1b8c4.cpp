// CCharClassModifyBumpedActionTrack unit: the reflection's default constructor, four empty string ids
// on the track root (the layout as game/UnkRootFourIds.h spells it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkRootFourIds.h"
#include "reflected/CCharClassModifyBumpedActionTrack.h"
#include "types.h"

extern UnkClass g_unk_71727abcd8 __attribute__((visibility("hidden")));

void CCharClassModifyBumpedActionTrack::refl_Construct(void* obj) {
    refl_GetClass();
    new (obj) UnkRootFourIds(&g_unk_71727abcd8);
}
