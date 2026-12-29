// CPlayerInfo unit: an input preset's constructor (its destructor is fn_7100f0f698): an empty name and a list
// with room for twenty pairs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/CPlayerInfo.h"
#include "game/UnkInputPreset_lf0f574.h"
#include "types.h"

UnkInputPreset_lf0f574::UnkInputPreset_lf0f574() : vtable(g_unk_7101caa4b0 + 2), name(g_empty_text, true), pairs(5) {
    pairs.Reserve(20);
}
