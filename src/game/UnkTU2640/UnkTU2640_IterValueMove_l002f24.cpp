// Unit 2640: the move assignment of the iterator value over a keyed collection of (string id, record) pairs,
// each record a string id and an array of 0x78-byte elements.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "game/UnkIdArrayPair_7101002f24.h"

using base::global::CStrId;

struct UnkIdArray78Entry_l002f24;
using UnkIdArray78Value_l002f24 = base::UnkIterValue<UnkIdArray78Entry_l002f24, CStrId>;

// Moves the pair `src` holds or refers to into the one `dst` holds or refers to.
UnkIdArray78Value_l002f24* fn_7101002f24(UnkIdArray78Value_l002f24* dst, UnkIdArray78Value_l002f24* src) {
    using Value = base::UnkIterValue<UnkIdArrayPair_7101002f24, CStrId>;
    Value* self = reinterpret_cast<Value*>(dst);
    Value* other = reinterpret_cast<Value*>(src);
    if (other->state == 1) {
        self->Index().ReleaseAndTake(other->value.index);
        self->Element() = static_cast<UnkIdArrayPair_7101002f24&&>(other->value.element);
    } else if (other->state == 2) {
        CStrId& key = *const_cast<CStrId*>(other->ref.index);
        self->Index().ReleaseAndTake(key);
        self->Element() = static_cast<UnkIdArrayPair_7101002f24&&>(*other->ref.element);
    }
    return dst;
}
