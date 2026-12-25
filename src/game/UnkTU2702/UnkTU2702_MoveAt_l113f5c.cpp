// Unit 2702 (CAIComponent): the "move element to index" function of the callback-set array: an index past the
// end of a growable array grows it first; the element at the index is then assigned from the given one, whose
// callbacks are emptied and whose owner is released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/UnkFlatSetVector_7101a20950.h"
#include "types.h"

void fn_7101113f5c(UnkFlatSetVector_7101a20950* self, const u32* index, UnkFlatSetElem_7101a20950* value) {
    u32 i = *index;
    self->GrowTo(i);
    UnkFlatSetElem_7101a20950* data = self->data;
    const base::CountedRef* from = &value->owner;
    UnkFlatSetElem_7101a20950* element = &data[i];
    fn_7100234f78(&element->owner, from);
    ErasedValueVector* callbacks = &value->callbacks;
    element->field_0x30 = value->field_0x30;
    fn_710023b29c(&element->callbacks, callbacks);
    value->field_0x30 = 0;
    fn_7100ad3588(callbacks);
    if (base::RefCounted* owner = value->owner.ptr) {
        if (--owner->ref_count == 0)
            owner->Delete();
        value->owner.ptr = nullptr;
    }
    data[i].field_0x40 = value->field_0x40;
}
