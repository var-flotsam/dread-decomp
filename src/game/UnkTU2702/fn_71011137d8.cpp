// Unit 2702: the move assignment of the callback-set array iterator's cached value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/UnkFlatSetVector_7101a20950.h"
#include "types.h"

// The cached (index, element) value: empty (0), owned (1) or referring to an iterator's (2).
struct UnkAssignValue_l1137d8 {
    union {
        struct {
            u32 index;
            UnkFlatSetElem_7101a20950 element;
        } value;
        struct {
            u32* index;
            UnkFlatSetElem_7101a20950* element;
        } ref;
    };
    u32 state;  // 0x50

    u32& Index() { return state == 2 ? *ref.index : value.index; }
    UnkFlatSetElem_7101a20950& Element() { return state == 2 ? *ref.element : value.element; }
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkAssignValue_l1137d8* fn_71011137d8(UnkAssignValue_l1137d8* self, UnkAssignValue_l1137d8* other) {
    UnkFlatSetElem_7101a20950* src;
    if (other->state == 1) {
        self->Index() = other->value.index;
        src = &other->value.element;
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        src = other->ref.element;
    } else {
        return self;
    }
    UnkFlatSetElem_7101a20950& dst = self->Element();
    fn_7100234f78(&dst.owner, &src->owner);
    dst.field_0x30 = src->field_0x30;
    fn_710023b29c(&dst.path, &src->path);
    src->field_0x30 = 0;
    fn_7100ad3588(&src->path);
    src->owner.Set(nullptr);
    dst.field_0x40 = src->field_0x40;
    return self;
}
