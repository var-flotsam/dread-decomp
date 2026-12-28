// Unit 2661 (CCutscene::CTunableCutscene): erase the 0x30-byte element an index iterator names from a vector: destroy it,
// move each later element down one and destroy the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkElem2661.h"
#include "types.h"

// The element's vtable-bearing view, used to destroy it.
struct UnkElemVirt_l06ef8c {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
};

static inline void EraseAt_l06ef8c(base::global::CRntVector<UnkElemVirt_l06ef8c>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].vf_0x0();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkElemVirt_l06ef8c* src = &self->data[i] + 1;
        new (src - 1) UnkElem2661(static_cast<UnkElem2661&&>(*reinterpret_cast<UnkElem2661*>(src)));
        (&self->data[i] + 1)->vf_0x0();
    }
    self->count = self->count - 1;
}

void fn_710106ef8c(base::global::CRntVector<UnkElemVirt_l06ef8c>* self, const u32* it) {
    UnkElemVirt_l06ef8c* base = reinterpret_cast<UnkElemVirt_l06ef8c*>(self);
    u64 offset = (u64)*it * sizeof(UnkElemVirt_l06ef8c);
    UnkElemVirt_l06ef8c* p = reinterpret_cast<UnkElemVirt_l06ef8c*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l06ef8c(self, (u32)(p - base));
}
