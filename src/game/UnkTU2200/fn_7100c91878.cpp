// Unit 2200: the move helper of the iterator value over a reflected array of 0x40-byte elements (ids and
// words, moved out of the source).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/UnkDestructors.h"
#include "game/UnkTU2200Elem_lc91f48.h"
#include "types.h"

using UnkTU2200Iter_lc91878 = base::UnkIterValue<UnkTU2200Elem_lc91f48>;

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100c91878(void* dst, const void* src) {
    UnkTU2200Iter_lc91878* self = static_cast<UnkTU2200Iter_lc91878*>(dst);
    UnkTU2200Iter_lc91878* other = static_cast<UnkTU2200Iter_lc91878*>(const_cast<void*>(src));
    self->state = 0;
    if (other->state == 1) {
        self->state = 1;
        new (&self->value) UnkTU2200Iter_lc91878::Value(static_cast<UnkTU2200Iter_lc91878::Value&&>(other->value));
    } else if (other->state == 2) {
        self->state = 1;
        UnkTU2200Iter_lc91878::Ref r = other->ref;
        new (&self->value) UnkTU2200Iter_lc91878::Value{static_cast<u32&&>(*const_cast<u32*>(r.index)),
                                                         static_cast<UnkTU2200Elem_lc91f48&&>(*r.element)};
    }
}
