// CCharClassShootActivatorComponent unit: the reflected destructor slot (+0x40) of the array of 0x48-byte entries,
// identical to the CBeamBoxComponent unit's fn_71008ab0b8
// (src/game/CCharClassShootActivatorComponent/UnkEntryVector_Clear_A4_b73.cpp, whose array layout is copied here):
// destroys every entry, then frees the buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkElement_7101a33fa0.h"
#include "types.h"

struct UnkClearVector_A4_b75 {
    UnkElement_7101a33fa0* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    void Clear() {
        for (u64 i = 0; i < count; ++i)
            data[i].Destroy();
        count = 0;
    }

    __attribute__((always_inline)) void Destroy() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};

void fn_71008904b0(UnkClearVector_A4_b75* self) {
    self->Destroy();
}
