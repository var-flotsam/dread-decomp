// CAbilitySonar's unit (tools/tu_map.py): clears the word at +0x3d0, calls the virtual at +0x20 of
// every object in the inline pointer list at +0x3d8 (count at +0x3d4) and empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSonarItem_b46a1 {
    struct VTable {
        void* slots[4];
        void (*vf_0x20)(UnkSonarItem_b46a1* self);
    };
    VTable* vtable;
};

struct UnkAbilitySonar_b46a1 {
    u8 pad_0x0[0x3d0];
    u32 field_0x3d0;
    base::UnkCountedArray<UnkSonarItem_b46a1*, 1> items;  // capacity unknown
};

void fn_7100336474(UnkAbilitySonar_b46a1* self) {
    self->field_0x3d0 = 0;
    for (UnkSonarItem_b46a1 **it = self->items.begin(), **end = self->items.end(); it != end; ++it)
        (*it)->vtable->vf_0x20(*it);
    self->items.count = 0;
}
