#pragma once

// The movie library's decoder (movie::Decoder), whose members are all out of line in the library; the
// movie stream units hold one at +0x50. Only what the hand-written sources call is declared (the port
// declares the same names in port/runtime/include/movie.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/MediaData.h"
#include "game/media/MovieBuffer.h"
#include "types.h"

namespace movie {
enum DecoderType : s32 {};
enum DecoderOutputFormat : s32 {};
enum DecoderMode : s32 {};
class DecoderEvents;

class Decoder {
public:
    Decoder(DecoderType type, DecoderOutputFormat format, DecoderMode mode, s32 priority);
    ~Decoder();
    s32 RegisterClientEvents(DecoderEvents* events);
    s32 Configure(MediaData* format);
    s32 GetOutputFormat(MediaData* out);
    s32 GetOutputBufferFormat(s32 index, MediaData* format);
    s32 GetOutputBuffer(s32 index, Buffer* buffer);
    s32 ReleaseOutputBufferIndex(s32 index);
};
}  // namespace movie
