// Unit 2200: erases the element at an index from an array of 0x40-byte elements (destroys it, moves the
// later ones down).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2200.h"
#include "game/UnkTU2200Elem_lc91f48.h"
#include "game/UnkArray_untyped.h"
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

// The index is taken again from the element's address and the array's, held without a type.
void fn_7100c91f48(base::global::CRntVector<UnkTU2200Elem_lc91f48>* self, const u32* index) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(self)->data);
    const UnkTU2200Elem_lc91f48* element = reinterpret_cast<const UnkTU2200Elem_lc91f48*>(begin) + *index;
    EraseAt_lc91f48(self, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkTU2200Elem_lc91f48)));
}
