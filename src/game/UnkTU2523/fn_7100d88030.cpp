// UnkTU2523 (CEntity): removes the entry an index iterator names from a vector of 0x40-byte polymorphic
// entries, moving the later ones down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

struct UnkEraseEntry_ld88030 {
    virtual ~UnkEraseEntry_ld88030();
    u8 pad_0x8[0x38];
};

static inline void EraseAt_ld88030(base::global::CRntVector<UnkEraseEntry_ld88030>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkEraseEntry_ld88030();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkEraseEntry_ld88030* src = &self->data[i] + 1;
        fn_71007b1928(src - 1, src);
        (&self->data[i] + 1)->~UnkEraseEntry_ld88030();
    }
    self->count = self->count - 1;
}

// The index is taken again from the element's address and the array's, held without a type.
void fn_7100d88030(base::global::CRntVector<UnkEraseEntry_ld88030>* self, const u32* index) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(self)->data);
    const UnkEraseEntry_ld88030* element = reinterpret_cast<const UnkEraseEntry_ld88030*>(begin) + *index;
    EraseAt_ld88030(self, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkEraseEntry_ld88030)));
}
