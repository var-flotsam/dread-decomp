// Copies of fn_7100d3f5d4 (src/base/reflection/fn_7100adae44.cpp) for another array type, naming their own callees and data
// (the comments are adapted from the original's): fn_710011ab88, fn_710011ac48, fn_710011b010, fn_710011b0d0. A value
// and an optional external array, with a pair referring to both: assignment copies the value and the array pointer and
// rebinds the pair. The in-place array (followed by 0x20 more bytes) frees its storage.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "game/UnkFreedVectorRecord.h"
#include "game/UnkValuePairRef.h"
#include "types.h"

struct UnkBoundValueArray_11ab88 {
    u32 value;
    UnkFreedVectorRecord* array;
    UnkValuePairRef<u32, UnkFreedVectorRecord> pair;
};
static_assert(__builtin_offsetof(UnkBoundValueArray_11ab88, pair.state) == 0x60, "");

static inline UnkBoundValueArray_11ab88* Assign(UnkBoundValueArray_11ab88* self, const UnkBoundValueArray_11ab88* other) {
    if (self != other) {
        self->value = other->value;
        self->array = other->array;
        if (self->array)
            self->pair.Set(&self->value, self->array);
        else
            self->pair.Reset();
    }
    return self;
}

UnkBoundValueArray_11ab88* fn_710011ab88(UnkBoundValueArray_11ab88* self, const UnkBoundValueArray_11ab88* other) { return Assign(self, other); }
UnkBoundValueArray_11ab88* fn_710011ac48(UnkBoundValueArray_11ab88* self, const UnkBoundValueArray_11ab88* other) { return Assign(self, other); }
UnkBoundValueArray_11ab88* fn_710011b010(UnkBoundValueArray_11ab88* self, const UnkBoundValueArray_11ab88* other) { return Assign(self, other); }
UnkBoundValueArray_11ab88* fn_710011b0d0(UnkBoundValueArray_11ab88* self, const UnkBoundValueArray_11ab88* other) { return Assign(self, other); }
