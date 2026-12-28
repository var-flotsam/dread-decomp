// Copies of fn_7100d43c6c (src/game/logic/collision/CCollider/fn_7100d3d424.cpp) for another element type, naming their own callees and
// data (the comments are adapted from the original's): fn_710011eff4, fn_7100125584, fn_7100124084. Move-assignments
// of arrays of records holding an array (which frees its storage) and 0x20 more bytes: the old elements are destroyed
// (the storage is kept), the other's array is taken and left empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "game/UnkFreedVectorRecord.h"
#include "types.h"

// The data pointer is a union member (no type-based alias info: it is reloaded after the
// element's other fields are moved).

UnkMovedArray<UnkFreedVectorRecord>* fn_710011eff4(UnkMovedArray<UnkFreedVectorRecord>* self,
                                                   UnkMovedArray<UnkFreedVectorRecord>* other) {
    if (self != other)
        self->MoveFrom(other);
    return self;
}

// The same array with a flag after it, taken last.
template <class T>
struct UnkFlaggedMovedArray : UnkMovedArray<T> {
    bool field_0x28;
    u8 unk_0x29[0xf];
    bool field_0x38;
};

UnkFlaggedMovedArray<UnkFreedVectorRecord>* fn_7100125584(UnkFlaggedMovedArray<UnkFreedVectorRecord>* self,
                                                          UnkFlaggedMovedArray<UnkFreedVectorRecord>* other) {
    if (self != other) {
        self->MoveFrom(other);
        self->field_0x38 = other->field_0x38;
    }
    return self;
}

// The same, the flag taken even when the array is moved onto itself.
UnkFlaggedMovedArray<UnkFreedVectorRecord>* fn_7100124084(UnkFlaggedMovedArray<UnkFreedVectorRecord>* self,
                                                          UnkFlaggedMovedArray<UnkFreedVectorRecord>* other) {
    if (self != other)
        self->MoveFrom(other);
    self->field_0x38 = other->field_0x38;
    return self;
}
