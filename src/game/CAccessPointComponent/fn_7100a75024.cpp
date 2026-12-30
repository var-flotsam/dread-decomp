// Copies of fn_7100e5cfd0, fn_7100e5ceb0 (src/game_aca57c/fn_7100e5ceb0.cpp), which the binary
// repeats at other addresses: fn_7100a75024, fn_7100a74f04.
// A pair's move constructor and its constructor from a moved key and a vector: the string id
// key is taken over (the source is left holding the empty id) and the vector of string ids is
// copied (base::UnkStrIdVec).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkIdVecEntry.h"
#include "types.h"

using base::global::StringPoolEntry;

void fn_7100a74f04(UnkIdVecEntry* self, UnkIdVecEntry* other) {
    new (self) UnkIdVecEntry(static_cast<UnkIdVecEntry&&>(*other));
}

void fn_7100a75024(UnkIdVecEntry* self, UnkMovedStrId* key, const base::UnkStrIdVec* ids) {
    new (self) UnkIdVecEntry(static_cast<UnkMovedStrId&&>(*key), *ids);
}
