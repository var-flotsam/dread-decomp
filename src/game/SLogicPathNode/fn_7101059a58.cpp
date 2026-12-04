// SLogicPathNode unit: erase element `index` of an array of 0x20-byte polymorphic path points: destroy it,
// then move each later element down one and destroy the moved-from one. Names and layouts are placeholders.
#include "game/SLogicPathNode.h"
#include "types.h"

struct UnkPathPointE {
    void** vtable;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    u8 pad_0x1c[0x4];

    void Destroy() { reinterpret_cast<void (*)(UnkPathPointE*)>(vtable[1])(this); }
};

struct UnkPathPointVec {
    u8 pad_0x0[0x8];
    UnkPathPointE* data;
    u32 count;
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7101059a58(UnkPathPointVec* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkPathPointE* dst = &self->data[i];
        UnkPathPointE* src = dst + 1;
        dst->vtable = reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10);
        dst->field_0x8 = src->field_0x8;
        dst->field_0xc = src->field_0xc;
        dst->field_0x10 = src->field_0x10;
        dst->field_0x18 = src->field_0x18;
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}
