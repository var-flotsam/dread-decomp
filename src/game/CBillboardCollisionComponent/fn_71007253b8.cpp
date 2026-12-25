// The element at an index of an array of 0x30-byte records (three string ids and three
// 8-byte values), growing the array to cover the index first (CRntVector::GrowAt).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCollisionRecord.h"
#include "types.h"

// GrowAt inlined whole (flatten): the original's out-of-line GrowAt copy for this array.
__attribute__((flatten)) UnkCollisionRecord& fn_71007253b8(base::global::CRntVector<UnkCollisionRecord>* self, u32 index) {
    return self->GrowAt(index);
}
