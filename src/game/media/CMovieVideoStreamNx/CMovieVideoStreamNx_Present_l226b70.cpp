// media::CMovieVideoStreamNx (unit 333): under the stream's lock, drops the decoded frames that are
// already late and copies the first one due into the frame texture. Names and layouts are placeholders.
#include "game/MediaData.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU172.h"
#include "types.h"

namespace movie {
class Buffer {
public:
    Buffer();
    explicit Buffer(u64 size);
    Buffer(void* data, u64 size);
    Buffer(const Buffer& other);
    ~Buffer();
    void SetRange(s32 offset, s32 size);
    void SetNvnDev(void* device);
    void SetNvnSync(void* sync);
    void SetDataAndCapacity(void* data, u64 capacity);

private:
    u8 storage[0x40];
};

class Decoder {
public:
    s32 GetOutputBufferFormat(s32 index, MediaData* format);
    s32 GetOutputBuffer(s32 index, Buffer* buffer);
    s32 ReleaseOutputBufferIndex(s32 index);
};
}  // namespace movie

// One decoded frame waiting to be shown.
struct UnkMovieFrame_l226b70 {
    s32 field_0x0;    // the decoder's output buffer index
    s64 field_0x8;    // the presentation time
    s32 field_0x10;   // 4: the last frame
};

// The ring of 64 decoded frames.
struct UnkMovieFrameRing_l226b70 {
    void* vtable;
    UnkMovieFrame_l226b70* read;
    UnkMovieFrame_l226b70* write;
    u64 count;
    UnkMovieFrame_l226b70 entries[64];

    void DropFront() {
        UnkMovieFrame_l226b70* next = read + 1;
        read = next == entries + 64 ? entries : next;
        --count;
    }
};

struct UnkMovieVideoStreamNx_l226b70 {
    u8 pad_0x0[0x40];
    u8 field_0x40;  // bit 2: paused
    u8 pad_0x41[0x7];
    s64 field_0x48;  // the time of the frame shown
    movie::Decoder field_0x50;
    u8 pad_0x51[0x3e0 - 0x51];
    nn::os::MutexType field_0x3e0;
    u64 field_0x400;
    UnkMovieFrameRing_l226b70 field_0x408;
    u8 pad_0xa28[0xc28 - 0xa28];
    u8* field_0xc28;  // the frame texture
    u8 pad_0xc30[0x18];
    s32 field_0xc48;  // frames still to skip
    u8 pad_0xc4c[0xc];
    u8 field_0xc58;  // a frame was shown
};
static_assert(__builtin_offsetof(UnkMovieVideoStreamNx_l226b70, field_0x408) == 0x408, "layout");
static_assert(__builtin_offsetof(UnkMovieVideoStreamNx_l226b70, field_0xc48) == 0xc48, "layout");
static_assert(__builtin_offsetof(UnkMovieVideoStreamNx_l226b70, field_0xc58) == 0xc58, "layout");

struct UnkMovieVideoStreamNx_b50;
bool fn_7100226d9c(UnkMovieVideoStreamNx_l226b70* self, s64 time, bool* late);
void fn_71002268dc(UnkMovieVideoStreamNx_b50* self, movie::MediaData* format);
void fn_710021ba40(UnkMovieVideoStreamNx_l226b70* self);
void fn_7100159bd0();
void fn_7100159be0();
void* fn_7100153d30(u32 index);

enum FrameTiming { kFrameDue, kFrameLate, kFrameEarly };

// fn_7100226d9c says whether the frame at `time` is late, or else whether it is not due yet.
inline FrameTiming GetFrameTiming(UnkMovieVideoStreamNx_l226b70* self, s64 time) {
    bool early = false;
    if (fn_7100226d9c(self, time, &early))
        return kFrameLate;
    return early ? kFrameEarly : kFrameDue;
}

struct UnkMovieVideoStreamNx2_b50;

s32 fn_7100226b70(UnkMovieVideoStreamNx2_b50* stream) {
    UnkMovieVideoStreamNx_l226b70* self = reinterpret_cast<UnkMovieVideoStreamNx_l226b70*>(stream);
    UnkMutexLock lock(&self->field_0x3e0);
    movie::Buffer buffer;
    UnkMovieFrameRing_l226b70& ring = self->field_0x408;
    u64 count = ring.count;
    while (count != 0) {
        if (self->field_0x40 & 4)
            break;
        UnkMovieFrame_l226b70* frame = ring.read;
        s64 time = frame->field_0x8;
        s32 kind = frame->field_0x10;
        s32 index = frame->field_0x0;
        FrameTiming timing = GetFrameTiming(self, time);
        if (timing == kFrameEarly)
            break;
        if (timing == kFrameLate) {
            if (kind == 4) {
                if (self->field_0xc48 > 0)
                    self->field_0xc48--;
                self->field_0x50.ReleaseOutputBufferIndex(index);
                ring.DropFront();
                fn_710021ba40(self);
                break;
            }
            if (count != 1) {
                // Not the last one: it is late, drop it.
                self->field_0x50.ReleaseOutputBufferIndex(index);
                ring.DropFront();
                count = ring.count;
                continue;
            }
        }

        self->field_0x48 = time;
        fn_7100159bd0();
        {
            movie::MediaData format;
            if (self->field_0x50.GetOutputBufferFormat(frame->field_0x0, &format) == 0)
                fn_71002268dc(reinterpret_cast<UnkMovieVideoStreamNx_b50*>(self), &format);
            format.Clear();
            u8* texture = self->field_0xc28;
            buffer.SetNvnDev(fn_7100153cd0());
            buffer.SetNvnSync(fn_7100153d30(0));
            buffer.SetDataAndCapacity(texture + 0x18, 8);
            buffer.SetRange(0, 0);
            if (self->field_0x50.GetOutputBuffer(frame->field_0x0, &buffer) == 0) {
                self->field_0x50.ReleaseOutputBufferIndex(frame->field_0x0);
                ring.DropFront();
                self->field_0xc58 = 1;
            }
            if (frame->field_0x10 == 4)
                fn_710021ba40(self);
        }
        fn_7100159be0();
        break;
    }
    return 0;
}
