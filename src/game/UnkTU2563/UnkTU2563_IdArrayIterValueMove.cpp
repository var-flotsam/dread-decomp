// Unit 2563: its copy of the move assignment of the iterator value over a keyed collection of (string id,
// array of string ids) pairs (game/UnkIdArray_la749e4.h; CAccessPointComponent's unit has the same,
// fn_7100a749e4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkIdArray_la749e4.h"
#include "types.h"

using base::global::CStrId;

// Moves the pair `other` holds or refers to into the one `self` holds or refers to.
UnkIdArrayValue_la749e4* fn_7100e5c990(UnkIdArrayValue_la749e4* self, UnkIdArrayValue_la749e4* other) {
    if (other->state == 1) {
        self->Index().ReleaseAndTake(other->value.index);
        self->Element() = static_cast<UnkIdArray_la749e4&&>(other->value.element);
    } else if (other->state == 2) {
        CStrId& key = *const_cast<CStrId*>(other->ref.index);
        self->Index().ReleaseAndTake(key);
        self->Element() = static_cast<UnkIdArray_la749e4&&>(*other->ref.element);
    }
    return self;
}
