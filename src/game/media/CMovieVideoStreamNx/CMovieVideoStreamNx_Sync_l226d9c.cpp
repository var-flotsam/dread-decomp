// Unit 333 (media::CMovieVideoStreamNx): checks a frame's time against a clock, counting the late ones and flagging
// the ones that are far early.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU0.h"
#include "game/UnkTU58.h"
#include "types.h"

struct UnkMovieClock_b50;
bool fn_710022073c(UnkMovieClock_b50* self, s64 time, s64 at, s64 limit);
bool fn_71002207e8(UnkMovieClock_b50* self, s64 time, s64* out, bool pastLimit);

struct UnkMovieSource_l226d9c {
    u8 pad_0x0[0xae0];
    u8 field_0xae0[1];
};

struct UnkMovieVideoStreamNx_l226d9c {
    u8 pad_0x0[0x30];
    UnkMovieSource_l226d9c* field_0x30;
    u8 pad_0x38[0xc20 - 0x38];
    s64 field_0xc20;
    u8 pad_0xc28[0x10];
    s64 field_0xc38;
    s64 field_0xc40;
    s32 field_0xc48;
    bool field_0xc4c;
    u8 pad_0xc4d[3];
    s64 field_0xc50;
};

struct UnkMovieVideoStreamNx_l226b70;

static const s64 kSyncWindow = 40000;

bool fn_7100226d9c(UnkMovieVideoStreamNx_l226b70* stream, s64 time, bool* farEarly) {
    UnkMovieVideoStreamNx_l226d9c* self = reinterpret_cast<UnkMovieVideoStreamNx_l226d9c*>(stream);
    *farEarly = false;
    self->field_0xc20 = time;
    if (self->field_0xc4c) {
        self->field_0xc4c = false;
        s64 start = fn_7100080b7c(g_unk_7101d47328);
        self->field_0xc40 = start;
        fn_710022073c(reinterpret_cast<UnkMovieClock_b50*>(self->field_0x30->field_0xae0), self->field_0xc20, start,
                      0x7fffffffffffffff);
    }
    s64 now = fn_7100080b7c(g_unk_7101d47328);
    s64 media = self->field_0xc20;
    s64 due;
    s64 clockTime = 0;
    if (fn_71002207e8(reinterpret_cast<UnkMovieClock_b50*>(self->field_0x30->field_0xae0), media, &clockTime, true)) {
        due = clockTime;
    } else {
        due = clockTime = media - self->field_0xc50 + now;
    }
    s64 late = now - due;
    self->field_0xc38 = -late;
    self->field_0xc50 = self->field_0xc20;
    bool result;
    if (late > kSyncWindow) {
        self->field_0xc48++;
        result = true;
    } else {
        if (late < -kSyncWindow) {
            *farEarly = true;
        }
        result = false;
    }
    if (self->field_0xc38 < 0) {
        self->field_0xc38 = 0;
    }
    return result;
}
