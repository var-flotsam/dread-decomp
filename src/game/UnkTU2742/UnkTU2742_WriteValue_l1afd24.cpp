// Unit 2742: writes a 16-byte value under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 'w').
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "game/UnkKeyedStream.h"
#include "types.h"

struct UnkValue16_l1afd24 {
    u8 bytes[0x10];
};

void fn_71011afd24(UnkKeyedStream* out, const void* const* key, const UnkValue16_l1afd24& value) {
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 'w'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    CRntFile_WriteElements(&out->stream, &value, sizeof(value), 1);
}
