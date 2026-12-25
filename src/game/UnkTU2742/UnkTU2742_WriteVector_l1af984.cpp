// Unit 2742: writes a 3D vector under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 'v').
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/math/CVector.h"
#include "game/UnkKeyedStream.h"
#include "types.h"

void fn_71011af984(UnkKeyedStream* out, const void* const* key, const base::math::CVector3D& value) {
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 'v'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    CRntFile_WriteElements(&out->stream, &value, sizeof(value), 1);
}
