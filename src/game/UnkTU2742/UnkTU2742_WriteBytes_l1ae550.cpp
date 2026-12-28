// Unit 2742: writes a sized byte buffer (its size, then its bytes) under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 'c').
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "game/UnkKeyedStream.h"
#include "types.h"

struct UnkSizedBytes_l1ae550 {
    u32 size;
    const void* data;  // 0x8
};

void fn_71011ae550(UnkKeyedStream* out, const void* const* key, const UnkSizedBytes_l1ae550* bytes) {
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 'c'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    CRntFile_Write(&out->stream, bytes, sizeof(bytes->size));
    CRntFile_WriteElements(&out->stream, bytes->data, 1, bytes->size);
}
