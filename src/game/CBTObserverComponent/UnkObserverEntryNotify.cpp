// In the CBTObserverComponent unit: finds the entry a numeric id names in the manager's map of
// parallel arrays at +0x90 (as fn_7100ca719c does) and, when there is one, passes it and a flag
// to fn_7100ca3518.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "game/UnkObject_7100ca719c.h"

struct UnkObserverEntryMap_7100ca79f0;

bool fn_7100ca3518(void* entry, bool flag);

void fn_7100ca79f0(UnkObserverEntryMap_7100ca79f0* manager_, u32 id, bool flag) {
    auto* manager = reinterpret_cast<UnkObject_7100ca719c*>(manager_);
    void** slot = UnkParallelFindSlotByValue(manager, id);
    if (slot != &manager->values[manager->count])
        fn_7100ca3518(*slot, flag);
}
