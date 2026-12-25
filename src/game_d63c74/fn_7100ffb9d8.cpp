// Move-assignment of a counted array of a file path id with three values, as fn_710104f9e4
// (src/game/CFXPool/CDefinition/fn_710104ee34.cpp): fn_7100ffb9d8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using namespace base::global;

// The id in CFilePathStrId's pool.

struct UnkIdValues_ffb9d8 {
    UnkPathIdTwoStep id;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
};

UnkMovedArray<UnkIdValues_ffb9d8>* fn_7100ffb9d8(UnkMovedArray<UnkIdValues_ffb9d8>* self, UnkMovedArray<UnkIdValues_ffb9d8>* other) {
    if (self != other)
        self->MoveFrom(other);
    return self;
}
