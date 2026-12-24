// UnkTU2523 (CEntity's unit): copy-constructs the cached (index, callback set) value of an iterator, from one
// that owns its pair or refers to it; the copy owns its own.
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "game/UnkCallbackSetIterValue.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "types.h"

// CLEANUP(steering): disable_tail_calls: the shared assignment of the callbacks is called, not jumped to
__attribute__((disable_tail_calls)) void fn_7100d87d90(
    UnkCallbackSetIterValue<UnkCallbackSet_7101a33fa0>* self,
    const UnkCallbackSetIterValue<UnkCallbackSet_7101a33fa0>* other) {
    new (self) UnkCallbackSetIterValue<UnkCallbackSet_7101a33fa0>(*other);
}
