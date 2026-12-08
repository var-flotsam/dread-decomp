// CCharClassCooldownXBossDamageShapesTrack's unit: the track's list of ids, read from one
// comma-separated string id. Names and layouts are placeholders.
#include "game/UnkLeftoverArg.h"
#include "game/UnkStrIdSplit.h"

// Replaces `out` with the ids of the comma-separated parts of `name` (the first argument is not read).
void fn_7100c12c00(UnkLeftoverArg, const base::global::CStrId* name, base::UnkStrIdVec* out) {
    UnkSplitStrIds(name, out);
}
