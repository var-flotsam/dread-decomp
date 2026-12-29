// The clear of a container of two parallel arrays (inner arrays and string ids) in CFXComponent's
// unit, as fn_7100eb1824 (src/game_aca57c/fn_7100eb1824.cpp): destroys the ids, then frees each
// inner array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMovableStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

using namespace base::global;

struct UnkFXIdValues {
    u32 field_0x0;
    u32 field_0x4;
    UnkMovableStrId id;
};

struct UnkFXIdValuesArrays {
    base::global::CRntVector<UnkFXIdValues>* records;
    UnkMovableStrId* ids;
    u32 count;
    u32 capacity;
};

void fn_7101157c08(UnkFXIdValuesArrays* self) {
    if (self->ids) {
        for (u64 i = 0; i < self->count; ++i)
            self->ids[i].~UnkMovableStrId();
    }
    if (self->records) {
        for (u64 i = 0; i < self->count; ++i)
            self->records[i].Free();
    }
    self->count = 0;
}
