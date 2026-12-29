// Unit 2702 (CAIComponent): the copy assignment of an iterator's cached (index, callback set element)
// value, shaped as the water pool's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/UnkFlatSetVector_7101a20950.h"
#include "types.h"

// The cached (index, element) value: empty (0), owned (1) or referring to an iterator's (2).
struct UnkAiIterValue_l1135c4 {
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

UnkAiIterValue_l1135c4* fn_71011135c4(UnkAiIterValue_l1135c4* self, UnkAiIterValue_l1135c4* other) {
    if (self == other)
        return self;
    self->Index() = other->Index();
    UnkFlatSetElem_7101a20950& src = other->Element();
    UnkFlatSetElem_7101a20950& dst = self->Element();
    const base::CountedRef* src_owner = &src.owner;
    fn_7100234f78(&dst.owner, src_owner);
    dst.field_0x30 = src.field_0x30;
    fn_710023b29c(&dst.path, &src.path);
    dst.field_0x40 = src.field_0x40;
    return self;
}
