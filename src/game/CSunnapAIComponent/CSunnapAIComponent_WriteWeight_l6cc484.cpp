// CSunnapAIComponent's unit: writes a float under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 'f').
// Inferred names, layouts and comments are unchecked unless marked.
#include <algorithm>

#include "game/UnkKeyedStream.h"
#include "types.h"

// The caller's names for the stream and the key.
struct UnkWeightTarget_b46a3 : UnkKeyedStream {};
struct UnkWeightKey_b46a3 {
    u64 value;
};

void fn_71006cc484(UnkWeightTarget_b46a3* out, const UnkWeightKey_b46a3* weightKey, f32 weight) {
    const void* const* key = reinterpret_cast<const void* const*>(weightKey);
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 'f'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    CRntFile_WriteElements(&out->stream, &weight, sizeof(weight), 1);
}
