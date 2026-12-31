// SLogicPathNode unit: erases the 0x50-byte element (UnkItem, include/game_s2/UnkItem50.h) an index iterator
// names from a vector: destroys it, moves each later element down one and destroys the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <type_traits>

#include "base/global/CRntVector.h"
#include "game/UnkArray_untyped.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

// An element's storage: the vector holds its elements as raw bytes.
using Storage = std::aligned_storage_t<sizeof(UnkItem), alignof(UnkItem)>;

static inline void EraseAt_l05edb8(base::global::CRntVector<UnkItem>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkItem();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkItem* dst = &self->data[i];
        new (dst) UnkItem(static_cast<UnkItem&&>(dst[1]));
        (&self->data[i] + 1)->~UnkItem();
    }
    self->count = self->count - 1;
}

void fn_710105edb8(base::global::CRntVector<UnkItem>* self, const u32* it) {
    const void* begin = reinterpret_cast<const UnkArray*>(self)->data;
    const Storage* element = static_cast<const Storage*>(begin) + *it;
    EraseAt_l05edb8(self, static_cast<u32>(reinterpret_cast<const UnkItem*>(element) - static_cast<const UnkItem*>(begin)));
}
