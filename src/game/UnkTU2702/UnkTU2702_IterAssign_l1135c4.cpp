// Unit 2702 (CAIComponent): the copy assignment of an iterator's cached (index, callback set element)
// value, shaped as the water pool's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/UnkCollectionIter.h"
#include "game/UnkFlatSetVector_7101a20950.h"

struct UnkAiIterValue_l1135c4;

UnkAiIterValue_l1135c4* fn_71011135c4(UnkAiIterValue_l1135c4* self_, UnkAiIterValue_l1135c4* other_) {
    auto* self = reinterpret_cast<base::UnkIterValue<UnkFlatSetElem_7101a20950>*>(self_);
    auto* other = reinterpret_cast<base::UnkIterValue<UnkFlatSetElem_7101a20950>*>(other_);
    if (self == other)
        return self_;
    self->Index() = other->Index();
    UnkFlatSetElem_7101a20950& src = other->Element();
    UnkFlatSetElem_7101a20950& dst = self->Element();
    const base::CountedRef* src_owner = &src.owner;
    fn_7100234f78(&dst.owner, src_owner);
    dst.field_0x30 = src.field_0x30;
    fn_710023b29c(&dst.path, &src.path);
    dst.field_0x40 = src.field_0x40;
    return self_;
}
