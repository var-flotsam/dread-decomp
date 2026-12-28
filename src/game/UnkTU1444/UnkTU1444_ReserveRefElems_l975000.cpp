// UnkTU1444: grows a vector of 0x18-byte (vtable, counted reference, u32) elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "types.h"

extern char g_unk_7101a854a8[];

namespace {

struct UnkRefElem_l975000;

struct UnkRefElemVtable_l975000 {
    void (*dtor)(UnkRefElem_l975000*);
};

struct UnkRefElem_l975000 {
    const UnkRefElemVtable_l975000* vtable;
    base::CountedRef ref;
    u32 value;

    UnkRefElem_l975000(UnkRefElem_l975000&& other) {
        vtable = reinterpret_cast<const UnkRefElemVtable_l975000*>(g_unk_7101a854a8 + 0x10);
        ref.ptr = nullptr;
        ref.Set(other.ref.ptr);
        value = other.value;
    }
    void Destroy() { vtable->dtor(this); }
};

}  // namespace

void fn_7100975000(base::global::CRntVector<u8>* vector, u32 capacity) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkRefElem_l975000>*>(vector);
    if (self->capacity >= capacity)
        return;
    auto* p = static_cast<UnkRefElem_l975000*>(self->allocator->Allocate((u64)capacity * sizeof(UnkRefElem_l975000), 8, self->flags));
    if (self->data) {
        UnkRefElem_l975000* src = self->data;
        UnkRefElem_l975000* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) UnkRefElem_l975000(static_cast<UnkRefElem_l975000&&>(*src));
            src->Destroy();
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = capacity;
}
