// CMissionLog's unit (tools/tu_map.py): the move helper of the iterator value over a reflected array of
// UnkMissionLogElem. Inferred names, layouts and comments are unchecked unless marked.
#include "game/GUI/CMissionLog/UnkMissionLogElem.h"
#include "base/UnkCollectionIter.h"

void fn_7100b5b054(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMissionLogElem>(dst, src);
}
