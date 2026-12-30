// A lookup in the CBTObserverComponent unit (unit 2216 of tools/tu_map.py): the entry a numeric id
// names in the manager's map of parallel arrays at +0x90 (base/UnkParallelFind.h; the ids are
// 32-bit words), or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "game/UnkObject_7100ca719c.h"

void* fn_7100ca719c(void* manager, u32 id) {
    return UnkParallelFindByValue(static_cast<UnkObject_7100ca719c*>(manager), id);
}
