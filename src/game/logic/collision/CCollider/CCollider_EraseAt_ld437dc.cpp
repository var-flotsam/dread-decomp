// game::logic::collision::CCollider's unit: the erase slot of a reflected array of byte arrays
// (base::global::CRntVector's layout, 0x28-byte elements): destroys the element an index iterator names and
// moves the later ones down one, destroying each moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

// An array of plain elements that frees its memory when destroyed.
struct UnkBytes_ld437dc : base::global::CRntVector<u8> {
    UnkBytes_ld437dc(UnkBytes_ld437dc&& other) : CRntVector(static_cast<CRntVector&&>(other)) {}
    ~UnkBytes_ld437dc() { Free(); }
};
static_assert(sizeof(UnkBytes_ld437dc) == 0x28, "element size");

using UnkByteArrays_ld437dc = base::global::CRntVector<UnkBytes_ld437dc>;

static inline void EraseAt_ld437dc(UnkByteArrays_ld437dc* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkBytes_ld437dc();
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkBytes_ld437dc* src = &self->data[i] + 1;
        new (src - 1) UnkBytes_ld437dc(static_cast<UnkBytes_ld437dc&&>(*src));
        (&self->data[i] + 1)->~UnkBytes_ld437dc();
    }
    self->count = self->count - 1;
}

// The array as reflection passes it, of no known type.
struct UnkArray_ld437dc;

void fn_7100d437dc(UnkArray_ld437dc* self, const u32* it) {
    // The index is taken back from the iterator's byte offset.
    UnkBytes_ld437dc* base = reinterpret_cast<UnkBytes_ld437dc*>(self);
    u64 offset = (u64)*it * sizeof(UnkBytes_ld437dc);
    UnkBytes_ld437dc* p = reinterpret_cast<UnkBytes_ld437dc*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_ld437dc(reinterpret_cast<UnkByteArrays_ld437dc*>(self), (u32)(p - base));
}
