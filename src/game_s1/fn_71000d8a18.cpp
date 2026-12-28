// Assignment of a pair of string ids held either in place or by reference (state 2), from
// another such pair, as fn_7100e70ab4 (src/base/reflection/fn_7100adae44.cpp) does for an id and four
// values: read and written through the state-dependent accessors: fn_71000d8a18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkValuePairRef.h"
#include "types.h"

using base::global::CStrId;

using UnkIdIdPair = UnkValuePairRef<CStrId, CStrId>;

UnkIdIdPair* fn_71000d8a18(UnkIdIdPair* self, UnkIdIdPair* other) {
    if (other != self) {
        self->GetX() = other->GetX();
        self->GetY() = other->GetY();
    }
    return self;
}
