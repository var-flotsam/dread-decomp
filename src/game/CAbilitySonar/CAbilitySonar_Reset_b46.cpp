// CAbilitySonar's unit (tools/tu_map.py): clears the word at +0x3d0, calls the virtual at +0x20 of
// every object in the inline pointer list at +0x3d8 (count at +0x3d4) and empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/UnkObject_7100336474.h"
#include "types.h"

struct UnkAbilitySonar_b46a1 {
    u8 pad_0x0[0x3d0];
    u32 field_0x3d0;
    base::UnkCountedArray<UnkObject_7100336474*, 1> items;  // capacity unknown
};

void fn_7100336474(UnkAbilitySonar_b46a1* self) {
    self->field_0x3d0 = 0;
    for (UnkObject_7100336474 **it = self->items.begin(), **end = self->items.end(); it != end; ++it)
        (*it)->vtable->vf_0x20(*it);
    self->items.count = 0;
}
