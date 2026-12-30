// Unit 2702: the move assignment of the callback-set array iterator's cached value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkCollectionIter.h"
#include "game/UnkTU341.h"
#include "types.h"

// The array's element (UnkFlatSetElem_7101a20950 of game/UnkFlatSetVector_7101a20950.h) as a callback set and the
// word after it, so that the element's move assignment is the set's followed by the word's.
struct UnkSet_l1137d8 {
    void* vtable;
    ErasedValueVector path;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38

    // Leaves the other set empty.
    UnkSet_l1137d8& operator=(UnkSet_l1137d8&& other) {
        fn_7100234f78(&owner, &other.owner);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&path, &other.path);
        other.field_0x30 = 0;
        fn_7100ad3588(&other.path);
        other.owner.Set(nullptr);
        return *this;
    }
};

struct UnkSetElem_l1137d8 : UnkSet_l1137d8 {
    u32 field_0x40;
};
static_assert(sizeof(UnkSetElem_l1137d8) == 0x48, "UnkSetElem_l1137d8 layout");

struct UnkAssignValue_l1137d8 : base::UnkIterValue<UnkSetElem_l1137d8> {};

// Move-assigns the pair `other` owns or refers to (nothing when it is empty), without a self check.
UnkAssignValue_l1137d8* fn_71011137d8(UnkAssignValue_l1137d8* self, UnkAssignValue_l1137d8* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        self->Element() = static_cast<UnkSetElem_l1137d8&&>(other->value.element);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        self->Element() = static_cast<UnkSetElem_l1137d8&&>(*other->ref.element);
    }
    return self;
}
