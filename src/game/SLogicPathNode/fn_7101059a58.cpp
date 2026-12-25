// SLogicPathNode unit: erase element `index` of an array of 0x20-byte polymorphic path points: destroy it,
// then move each later element down one and destroy the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/SLogicPathNode.h"
#include "game/UnkPathPointVec.h"
#include "types.h"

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
