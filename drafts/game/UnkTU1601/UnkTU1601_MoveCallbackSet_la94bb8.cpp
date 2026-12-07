// Unit 1601: moves the (index, callback set) pair an iterator value holds or refers to into another.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "types.h"

struct UnkCallbackSetElem_la94bb8 {
    void* vtable;
    ErasedValueVector callbacks;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    u32 field_0x40;
};
static_assert(__builtin_offsetof(UnkCallbackSetElem_la94bb8, field_0x40) == 0x40, "layout");

// The cached (index, element) value: empty (0), owned (1) or referring to an iterator's (2).
struct UnkCallbackSetIterValue_la94bb8 {
    union {
        struct {
            u32 index;
            UnkCallbackSetElem_la94bb8 element;
        } value;
        struct {
            u32* index;
            UnkCallbackSetElem_la94bb8* element;
        } ref;
    };
    u32 state;  // 0x50

    u32& Index() { return state == 2 ? *ref.index : value.index; }
    UnkCallbackSetElem_la94bb8& Element() { return state == 2 ? *ref.element : value.element; }
};

static inline void MoveElem(UnkCallbackSetElem_la94bb8& dst, UnkCallbackSetElem_la94bb8& src) {
    fn_710031d208(&dst.owner, &src.owner);
    dst.field_0x30 = src.field_0x30;
    fn_710023b29c(&dst.callbacks, &src.callbacks);
    src.field_0x30 = 0;
    fn_7100ad3588(&src.callbacks);
    if (auto* p = src.owner.ptr) {
        if (--p->ref_count == 0)
            delete p;
        src.owner.ptr = nullptr;
    }
    dst.field_0x40 = src.field_0x40;
}

UnkCallbackSetIterValue_la94bb8* fn_7100a94bb8(UnkCallbackSetIterValue_la94bb8* self,
                                               UnkCallbackSetIterValue_la94bb8* other) {
    UnkCallbackSetElem_la94bb8* src;
    if (other->state == 1) {
        self->Index() = other->value.index;
        src = &other->value.element;
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        src = other->ref.element;
    } else {
        return self;
    }
    MoveElem(self->Element(), *src);
    return self;
}
