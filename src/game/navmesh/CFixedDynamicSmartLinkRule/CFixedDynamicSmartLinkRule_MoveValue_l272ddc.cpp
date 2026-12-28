// Unit 354 (navmesh::CFixedDynamicSmartLinkRule's unit): moves the (index, value) pair an iterator
// value holds or refers to into the one another holds or refers to (no self-check).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkNavRuleValues_A1_b75.h"
#include "base/UnkCollectionIter.h"
#include "types.h"

using UnkNavRuleIterValue_l272ddc = base::UnkIterValue<UnkNavRuleValue_A1_b75, u32>;

// Moves the element an owning iterator value holds into the one `self` holds or refers to.
// CLEANUP(steering): barrier: keeps the address of the held element apart from its loads
static inline void MoveOwnedElement(UnkNavRuleIterValue_l272ddc* self, UnkNavRuleIterValue_l272ddc* other) {
    UnkNavRuleValue_A1_b75* from = &other->value.element;
    UnkNavRuleValue_A1_b75* to = &self->Element();
    // Keeps the element's address an instruction of its own, apart from the loads of its fields.
    asm("" : "+r"(from));
    *to = static_cast<UnkNavRuleValue_A1_b75&&>(*from);
}

// CLEANUP(steering): barrier: keeps the address of the held element apart from its loads (MoveOwnedElement)
UnkNavRuleIterValue_l272ddc* fn_7100272ddc(UnkNavRuleIterValue_l272ddc* self, UnkNavRuleIterValue_l272ddc* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        MoveOwnedElement(self, other);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        self->Element() = static_cast<UnkNavRuleValue_A1_b75&&>(*other->ref.element);
    }
    return self;
}
