// SLogicPathNode unit: erase the 0x20-byte path point an index iterator names from a vector: destroy it, move each
// later point down one and destroy the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/SLogicPathNode.h"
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710105de5c(base::global::CRntVector<UnkPathPoint_l05de5c>* self, const u32* it) {
    UnkPathPoint_l05de5c* base = reinterpret_cast<UnkPathPoint_l05de5c*>(self);
    u64 offset = (u64)*it * sizeof(UnkPathPoint_l05de5c);
    UnkPathPoint_l05de5c* p = reinterpret_cast<UnkPathPoint_l05de5c*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l05de5c(self, (u32)(p - base));
}
