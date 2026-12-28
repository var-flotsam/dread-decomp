// GUI::IDisplayObjectTrack's unit: writes a bool under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 'b').
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "game/UnkKeyedStream.h"
#include "types.h"

void fn_7100b18a14(UnkKeyedStream* out, const void* const* key, bool value) {
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 'b'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    CRntFile_WriteElements(&out->stream, &value, sizeof(value), 1);
}
