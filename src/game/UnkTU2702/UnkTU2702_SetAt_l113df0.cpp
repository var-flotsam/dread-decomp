// Unit 2702 (CAIComponent): the "set element at index" function of the callback-set array: an index
// past the end of a growable array grows it first (zeroed, then constructed new elements); the element at
// the index is then copy-assigned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/UnkFlatSetVector_7101a20950.h"
#include "types.h"

void fn_7101113df0(UnkFlatSetVector_7101a20950* self, const u32* index, const UnkFlatSetElem_7101a20950* value) {
    u32 i = *index;
    self->GrowTo(i);
    const base::CountedRef* from = &value->owner;
    UnkFlatSetElem_7101a20950* element = &self->data[i];
    fn_7100234f78(&element->owner, from);
    element->field_0x30 = value->field_0x30;
    fn_710023b29c(&element->callbacks, &value->callbacks);
    element->field_0x40 = value->field_0x40;
}
