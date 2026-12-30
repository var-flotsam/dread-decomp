// game::logic::collision::CCollider unit: the body of the move assignment of a reflected iterator value
// (index and a base::global::CRntVector element, held in place or by reference); its caller, fn_7100d431c0,
// checks for self-assignment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

using UnkVecIterValue_ld431f0 = base::UnkIterValue<base::global::CRntVector<u8>, u32>;

UnkVecIterValue_ld431f0& fn_7100d431f0(UnkVecIterValue_ld431f0* self, UnkVecIterValue_ld431f0* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        self->Element() = static_cast<base::global::CRntVector<u8>&&>(other->value.element);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        self->Element() = static_cast<base::global::CRntVector<u8>&&>(*other->ref.element);
    }
    return *self;
}
