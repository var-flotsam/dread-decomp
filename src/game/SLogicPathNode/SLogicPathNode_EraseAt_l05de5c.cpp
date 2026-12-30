// SLogicPathNode unit: erase the 0x20-byte path point an index iterator names from a vector: destroy it, move each
// later point down one and destroy the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/SLogicPathNode.h"
#include "game/UnkArray_untyped.h"
#include "types.h"

struct UnkPathPoint_l05de5c {
    virtual void vf_0x0();
    virtual void vf_0x8();  // destroys
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    u32 pad_0x1c;
};

struct UnkPathPointRaw_l05de5c {
    void* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    u32 pad_0x1c;
};

static inline void EraseAt_l05de5c(base::global::CRntVector<UnkPathPoint_l05de5c>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].vf_0x8();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkPathPointRaw_l05de5c* dst = reinterpret_cast<UnkPathPointRaw_l05de5c*>(&self->data[i]);
        UnkPathPointRaw_l05de5c* src = dst + 1;
        dst->vtable = g_unk_7101cac8f0 + 0x10;
        dst->field_0x8 = src->field_0x8;
        dst->field_0xc = src->field_0xc;
        dst->field_0x10 = src->field_0x10;
        dst->field_0x18 = src->field_0x18;
        (&self->data[i] + 1)->vf_0x8();
    }
    self->count = self->count - 1;
}

// The index is taken again from the element's address and the array's, held without a type.
void fn_710105de5c(base::global::CRntVector<UnkPathPoint_l05de5c>* self, const u32* it) {
    const u8* begin = static_cast<const u8*>(reinterpret_cast<const UnkArray*>(self)->data);
    const UnkPathPoint_l05de5c* element = reinterpret_cast<const UnkPathPoint_l05de5c*>(begin) + *it;
    EraseAt_l05de5c(self, static_cast<u32>((reinterpret_cast<const u8*>(element) - begin) / sizeof(UnkPathPoint_l05de5c)));
}
