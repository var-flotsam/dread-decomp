// Unit 369 (tools/tu_map.py): takes an object out of the list for its cell, then tells the
// removal listeners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObjectTracker.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

void fn_71002b1de0(void* tracker, void* entry) {
    UnkObjectTracker* self = static_cast<UnkObjectTracker*>(tracker);
    u64 object = reinterpret_cast<u64>(entry);
    if (!object)
        return;
    UnkTrackedObjectList* list = self->ListOf(object);
    u64* pos = FindTracked(list, object);
    if (pos == list->end())
        return;
    list->EraseAt(static_cast<u32>(pos - list->data));
    base::refl_DeferredInvoke<UnkClone_fn_71002b1eac, u64>(&self->removed, &object);
}
