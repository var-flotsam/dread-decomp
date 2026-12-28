// Unit 369 (tools/tu_map.py): adds an object to the list for its cell unless it is there already,
// then tells the listeners for added objects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObjectTracker.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

void fn_71002b1c7c(UnkObjectTracker* self, u64 object) {
    if (!object)
        return;
    UnkTrackedObjectList* list = self->ListOf(object);
    if (FindTracked(list, object) != list->end())
        return;
    list->PushBack(object);
    base::refl_DeferredInvoke<UnkClone_fn_71002b1eac, u64>(&self->added, &object);
}
