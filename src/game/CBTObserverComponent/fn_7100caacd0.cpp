// CBTObserverComponent unit: finds the entry a numeric id names in the manager's map of parallel
// arrays at +0x128 and, when there is one, hands it and the id to fn_7100ca0118.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "game/CBTObserverComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkObserverSlotMap.h"

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100caacd0(UnkObserverSlotMap* manager, const u32* id) {
    UnkObserverSlot* slot = UnkParallelFindSlotByValue(manager, *id);
    if (slot != &manager->values[manager->count])
        fn_7100ca0118(slot, id);
    return false;
}
