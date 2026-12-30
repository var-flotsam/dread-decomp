// Unit 2563 of tools/tu_map.py (no reliable name; hint CMinimapData): clearing a table of 0x60-byte list pairs keyed by string ids: the keys are
// released, each value's two lists freed, and the count zeroed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFreedVectorPair.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

struct UnkRec60IdArray_b0223;

struct UnkIdTable_o0312 {
    UnkFreedVectorPair* values;
    UnkStrIdTwoStep* keys;
    u32 count;
};

void fn_7100e4efa0(UnkRec60IdArray_b0223* table) {
    UnkIdTable_o0312* self = reinterpret_cast<UnkIdTable_o0312*>(table);
    if (self->keys && self->count) {
        for (u64 i = 0; i < self->count; ++i)
            self->keys[i].~UnkStrIdTwoStep();
    }
    if (self->values && self->count) {
        u64 offset = 0;
        for (u64 i = 0; i < self->count; offset += sizeof(UnkFreedVectorPair), ++i)
            reinterpret_cast<UnkFreedVectorPair*>(reinterpret_cast<u8*>(self->values) + offset)->~UnkFreedVectorPair();
    }
    self->count = 0;
}
