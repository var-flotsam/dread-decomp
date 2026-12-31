// CSpawnPointComponent unit (2704): erases the entry at the given index from the 0x40-byte entry array
// (CRntVector::EraseAt): destroys it, moves the later entries down one place, destroying each moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CSpawnGroupComponent.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkSpawnHolder.h"
#include "types.h"

static inline void EraseAt_l13156c(base::global::CRntVector<UnkSpawnHolder>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkSpawnHolder();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkSpawnHolder* src = &self->data[i] + 1;
        fn_710111fd80(src - 1, src);
        (&self->data[i] + 1)->~UnkSpawnHolder();
    }
    self->count = self->count - 1;
}

// The index is taken again from the element's address and the array's, held without a type.
void fn_710113156c(base::global::CRntVector<UnkSpawnHolder>* self, const u32* index) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(self)->data);
    const UnkSpawnHolder* element = reinterpret_cast<const UnkSpawnHolder*>(begin) + *index;
    EraseAt_l13156c(self, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkSpawnHolder)));
}
