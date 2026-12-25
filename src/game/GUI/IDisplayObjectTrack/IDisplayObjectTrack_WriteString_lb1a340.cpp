// GUI::IDisplayObjectTrack's unit: writes a string, as a 256-byte field, under a pointer-sized key into a keyed stream,
// at the key's recorded position or at a new one with a new record (kind 's').
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cstring>

#include "game/UnkKeyedStream.h"
#include "types.h"

// The caller's name for the stream.
struct UnkTrackOut_A5_b73 : UnkKeyedStream {};

// The size of a string field: a longer string is cut, a shorter one padded with zeros.
static constexpr u64 kFieldSize = 0x100;

void fn_7100b1a340(UnkTrackOut_A5_b73* out, const u64* trackKey, const char* text) {
    const void* const* key = reinterpret_cast<const void* const*>(trackKey);
    UnkKeyedRecordIter it = std::find_if(out->begin(), out->end(), UnkKeyIs{key});
    u64 position = fn_710007c1a4(&out->stream);
    if (it == out->end())
        out->records.PushBackCopy(UnkKeyedRecord(position, *key, 's'));
    else
        position = it->position;
    CRntFile_Seek(&out->stream, position, 0);
    u64 length = std::strlen(text) + 1;
    u64 written = length < kFieldSize ? length : kFieldSize;
    CRntFile_Write(&out->stream, text, written);
    if (length < kFieldSize)
        CRntFile_Fill(&out->stream, 0, kFieldSize - written);
}
