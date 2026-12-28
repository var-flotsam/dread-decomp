// CMissionLog's unit (tools/tu_map.py): the reflected End of the array of mission log elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GUI/CMissionLog/UnkMissionLogPair.h"
#include "types.h"

void fn_7100b5cdc0(const base::global::CRntVector<UnkMissionLogContents>* v, UnkMissionLogIter* out) {
    base::refl_End(v, out);
}
