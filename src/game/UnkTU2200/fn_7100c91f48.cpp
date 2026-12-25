// Unit 2200: erases the element at an index from an array of 0x40-byte elements (destroys it, moves the
// later ones down).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2200.h"
#include "game/UnkTU2200Elem_lc91f48.h"
#include "types.h"

static inline void EraseAt_lc91f48(base::global::CRntVector<UnkTU2200Elem_lc91f48>* self, u32 index) {
    if (index >= self->count)
        return;
    // The element's destructor is out of line (game/UnkTU2200.h).
    fn_7100c8a490(&self->data[index]);
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkTU2200Elem_lc91f48* src = &self->data[i] + 1;
        new (src - 1) UnkTU2200Elem_lc91f48(static_cast<UnkTU2200Elem_lc91f48&&>(*src));
        fn_7100c8a490(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

// NON_MATCHING(minor): order: the original loads the data pointer before the two shifts that widen the index, ours
// after them.
void fn_7100c91f48(base::global::CRntVector<UnkTU2200Elem_lc91f48>* self, const u32* index) {
    // The index again, from the element's address less the base's: any base gives the same.
    auto* base = reinterpret_cast<UnkTU2200Elem_lc91f48*>(self);
    u64 offset = (u64)*index * sizeof(UnkTU2200Elem_lc91f48);
    auto* p = reinterpret_cast<UnkTU2200Elem_lc91f48*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_lc91f48(self, (u32)(p - base));
}
