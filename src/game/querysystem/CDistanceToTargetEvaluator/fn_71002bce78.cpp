// Copy assignment of a record with two string ids around a counter and a trailing word (four identical copies).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkRec.h"
#include "types.h"

using base::global::CStrId;

UnkRec* fn_71002bce78(UnkRec* self, const UnkRec* other) {
    if (self != other) {
        self->field_0x8 = other->field_0x8;
        self->field_0x10 = other->field_0x10;
        self->sFunction = other->sFunction;
        self->field_0x20 = other->field_0x20;
    }
    return self;
}
