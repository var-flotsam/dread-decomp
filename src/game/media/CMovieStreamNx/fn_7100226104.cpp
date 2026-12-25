// media::CMovieStreamNx: takes decoder input buffer `index`, fills it from the source object and sends it
// back for decoding; answers 1 on success and 5 when no buffer was available.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/media/MovieBuffer.h"

struct UnkMovieDecoder;
struct UnkMovieSource226104;

struct UnkMovieSourceVt226104 {
    void* pad_0x0[10];
    s32 (*fill)(UnkMovieSource226104*, movie::Buffer*);  // 0x50
    void (*done)(UnkMovieSource226104*);                  // 0x58
    void (*flags)(UnkMovieSource226104*, u64*);           // 0x60
};

struct UnkMovieSource226104 {
    UnkMovieSourceVt226104* vt;
};

struct UnkMovieShared226104 {
    u8 pad_0x0[0xad8];
    UnkMovieSource226104* source;  // 0xad8
};

struct UnkMovieStream226104 {
    u8 pad_0x0[0x30];
    UnkMovieShared226104* shared;  // 0x30
    u8 pad_0x38[0x18];
    u8 decoder[1];  // 0x50
};

s32 fn_7101239df0(void* decoder, u32 index, movie::Buffer* buffer);  // movie::Decoder::GetInputBuffer
void fn_7101239e00(void* decoder, u32 index, s32 offset, s32 size, u64 flags,
                   s32 last);  // movie::Decoder::SendInputBufferForDecode
s32 fn_7101239b20(movie::Buffer* buffer);  // movie::Buffer::Size
s32 fn_7101239ba0(movie::Buffer* buffer);  // movie::Buffer::Offset

// As its caller (src/game/media/CMovieStreamNx/CMovieStreamNx_Decode_ovb0003.cpp) declares it.
struct UnkMovieStreamNx_ovb0003;

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
s32 fn_7100226104(UnkMovieStreamNx_ovb0003* stream, s32 index) {
    UnkMovieStream226104* self = reinterpret_cast<UnkMovieStream226104*>(stream);
    movie::Buffer buffer;
    u64 flags = 0;
    s32 result = fn_7101239df0(self->decoder, index, &buffer);
    if (result == 0) {
        buffer.SetRange(0, 0);
        UnkMovieSource226104* src = self->shared->source;
        result = src->vt->fill(src, &buffer);
        s32 last = 4;
        if (result == 0) {
            if (fn_7101239b20(&buffer) > 0) {
                last = 0;
            }
        }
        src = self->shared->source;
        src->vt->flags(src, &flags);
        s32 offset = fn_7101239ba0(&buffer);
        s32 size = fn_7101239b20(&buffer);
        fn_7101239e00(self->decoder, index, offset, size, flags, last);
        src = self->shared->source;
        src->vt->done(src);
    }
    return result == 0 ? 1 : 5;
}
