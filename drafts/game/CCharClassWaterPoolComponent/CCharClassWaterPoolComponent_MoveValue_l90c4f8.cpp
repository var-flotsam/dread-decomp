// CCharClassWaterPoolComponent unit: moves the (index, element) pair an iterator value holds or
// refers to into another, for the array of callback sets. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkCollectionIter.h"
#include "types.h"

struct UnkWaterPoolMoveElem_l90c4f8 {
    void* vtable;
    ErasedValueVector callbacks;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    u32 field_0x40;

    // Moves the element's parts out of other, leaving it without callbacks or owner.
    void Take(UnkWaterPoolMoveElem_l90c4f8& other) {
        fn_710031d208(&owner, &other.owner);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        other.field_0x30 = 0;
        fn_7100ad3588(&other.callbacks);
        if (base::RefCounted* p = other.owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.owner.ptr = nullptr;
        }
        field_0x40 = other.field_0x40;
    }
};

using UnkWaterPoolMoveValue_l90c4f8 = base::UnkIterValue<UnkWaterPoolMoveElem_l90c4f8, u32>;

UnkWaterPoolMoveValue_l90c4f8* fn_710090c4f8(UnkWaterPoolMoveValue_l90c4f8* self,
                                             UnkWaterPoolMoveValue_l90c4f8* other) {
    UnkWaterPoolMoveElem_l90c4f8* src;
    if (other->state == 1) {
        self->Index() = other->value.index;
        src = &other->value.element;
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        src = other->ref.element;
    } else {
        return self;
    }
    UnkWaterPoolMoveElem_l90c4f8& dst = self->Element();
    dst.Take(*src);
    return self;
}
