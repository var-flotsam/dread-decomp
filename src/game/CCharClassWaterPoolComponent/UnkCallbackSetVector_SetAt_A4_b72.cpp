// CCharClassWaterPoolComponent unit: the reflected "set at index" slots (+0x140 copy, +0x148 move) of the array of
// 0x48-byte callback sets that src/game/CCharClassWaterPoolComponent/fn_710090dbb4.cpp handles. A growable array
// is first grown to hold the index (Reserve to the next step multiple, then to index + 1) and the new entries
// default-constructed (an empty callback list, scale -1.0f); then the entry at the index is assigned from the given
// one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/UnkFlatLink_7101a33fa0.h"
#include "types.h"

struct UnkSetElem_A4_b72 : UnkFlatLink_7101a33fa0 {
    f32 field_0x40 = -1.0f;
};
static_assert(sizeof(UnkSetElem_A4_b72) == 0x48, "layout");

struct UnkCallbackSetVector_7101a33fa0;

struct UnkSetVector_A4_b72 {
    UnkSetElem_A4_b72* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    inline void GrowTo(u32 index) {
        if (growable && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            fn_710090d00c(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), n);
            fn_710090d00c(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), index + 1);
            for (u32 i = count; i < index + 1; ++i)
            {
                UnkSetElem_A4_b72* e = &data[i];
                new (e) UnkSetElem_A4_b72();
            }
            count = index + 1;
        }
    }
};

void fn_710090ca8c(UnkSetVector_A4_b72* self, const u32* index, const UnkSetElem_A4_b72* value) {
    u32 i = *index;
    self->GrowTo(i);
    const base::CountedRef* src = &value->field_0x38;
    UnkSetElem_A4_b72* e = &self->data[i];
    fn_710031d208(&e->field_0x38, src);
    e->field_0x30 = value->field_0x30;
    fn_710023b29c(e->Vector(), value->Vector());
    e->field_0x40 = value->field_0x40;
}

// The move slot: the given entry's list is emptied (fn_7100ad3588) and its owner released after the assignment.
void fn_710090cc04(UnkSetVector_A4_b72* self, const u32* index, UnkSetElem_A4_b72* value) {
    u32 i = *index;
    self->GrowTo(i);
    UnkSetElem_A4_b72* data = self->data;
    const base::CountedRef* src = &value->field_0x38;
    UnkSetElem_A4_b72* e = &data[i];
    fn_710031d208(&e->field_0x38, src);
    ErasedValueVector* list = value->Vector();
    e->field_0x30 = value->field_0x30;
    fn_710023b29c(e->Vector(), list);
    value->field_0x30 = 0;
    fn_7100ad3588(list);
    if (base::RefCounted* p = value->field_0x38.ptr) {
        if (--p->ref_count == 0)
            p->Delete();
        value->field_0x38.ptr = nullptr;
    }
    data[i].field_0x40 = value->field_0x40;
}
