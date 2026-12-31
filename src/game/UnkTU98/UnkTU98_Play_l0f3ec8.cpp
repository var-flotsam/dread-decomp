// Unit 98: starts the controller's sound on its current player with a fade-in of `time` seconds and
// sets the sound's volume and send; whether the start succeeded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "types.h"

// One track of a streamed sound.
struct UnkAtkTrack_l0f3ec8 {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
    u8 field_0x3;  // not set
    u8 main_send;
    u8 fx_send[3];
    u8 field_0x8;
    u8 field_0x9;
    u8 field_0xa;
    u8 channel_count;
    s8 channels[2];  // -1: none

    UnkAtkTrack_l0f3ec8()
        : field_0x0(0), field_0x1(0), field_0x2(0), main_send(0x7f), field_0x8(0x40), field_0x9(0), field_0xa(0),
          channel_count(0) {
        for (s8& channel : channels)
            channel = -1;
        for (u8& send : fx_send)
            send = 0;
    }
};
static_assert(sizeof(UnkAtkTrack_l0f3ec8) == 0xe, "UnkAtkTrack_l0f3ec8 layout");

// A streamed sound's part of the start info.
struct UnkAtkStreamInfo_l0f3ec8 {
    u64 field_0x0;
    u32 field_0x8;
    f32 field_0xc;
    u8 main_send;
    u8 fx_send[3];
    UnkAtkTrack_l0f3ec8 tracks[8];  // 0x14
    u32 field_0x84;
    u32 field_0x88;
    s32 field_0x8c;
    u64 field_0x90;

    UnkAtkStreamInfo_l0f3ec8()
        : field_0x0(0), field_0x8(0), field_0xc(1.0f), main_send(0x7f), field_0x84(0), field_0x88(0), field_0x8c(-1),
          field_0x90(0) {
        for (u8& send : fx_send)
            send = 0;
    }
};
static_assert(sizeof(UnkAtkStreamInfo_l0f3ec8) == 0x98, "UnkAtkStreamInfo_l0f3ec8 layout");

struct UnkAtkWaveInfo_l0f3ec8 {
    u64 field_0x0;
    u8 field_0x8;
    u8 pad_0x9[0x3];
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[0x3];

    UnkAtkWaveInfo_l0f3ec8() : field_0x0(0), field_0x8(0), field_0xc(0), field_0x10(0x7f), field_0x14(0) {}
};

// Whether a sound loops.
struct UnkAtkLoopInfo_l0f3ec8 {
    u32 flags;  // which of the fields below apply
    bool looped;
    u8 pad_0x5[0x3];

    UnkAtkLoopInfo_l0f3ec8() : flags(0) {}
    void SetLooped(bool on) {
        looped = on;
        flags |= 1;
    }
};

struct UnkAtkRange_l0f3ec8 {
    u8 field_0x0;
    u8 pad_0x1[0x3];
    u32 field_0x4;
    u32 field_0x8;

    UnkAtkRange_l0f3ec8() : field_0x0(0), field_0x4(0), field_0x8(0) {}
};

struct UnkAtkStartInfo_l0f3ec8 {
    u32 flags;  // 0x0, which of the fields below apply
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x8];
    u64 field_0x18;
    u64 field_0x20;
    s64 field_0x28;
    s64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u64 field_0x60;
    u8 field_0x68;
    u8 pad_0x69[0x7];
    UnkAtkStreamInfo_l0f3ec8 stream;  // 0x70
    UnkAtkRange_l0f3ec8 range;  // 0x108
    u8 pad_0x114[0x4];
    UnkAtkWaveInfo_l0f3ec8 wave;  // 0x118
    UnkAtkLoopInfo_l0f3ec8 loop;  // 0x130
    u8 field_0x138;
    u8 pad_0x139[0x7];
    u64 field_0x140;
    u64 field_0x148;
    u64 field_0x150;
    u64 field_0x158;
    u8 field_0x160;
    u8 pad_0x161[0x7];

    UnkAtkStartInfo_l0f3ec8()
        : flags(0), field_0x18(0), field_0x20(0), field_0x28(-1), field_0x30(-1), field_0x38(0),
          field_0x40(0), field_0x48(0), field_0x50(0), field_0x58(0), field_0x60(0), field_0x68(0),
          field_0x138(0), field_0x140(0), field_0x148(0), field_0x150(0), field_0x158(0), field_0x160(1) {}
};
static_assert(sizeof(UnkAtkStartInfo_l0f3ec8) == 0x168, "UnkAtkStartInfo_l0f3ec8 layout");
static_assert(__builtin_offsetof(UnkAtkStartInfo_l0f3ec8, stream) == 0x70, "UnkAtkStartInfo_l0f3ec8 layout");
static_assert(__builtin_offsetof(UnkAtkStartInfo_l0f3ec8, loop) == 0x130, "UnkAtkStartInfo_l0f3ec8 layout");

struct UnkAtkPlayer_l0f3ec8 {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;  // volume
};

// nn::atk's result of a start: 0 when it succeeded.
struct UnkAtkStartResult {
    s32 code;
};

struct UnkAtkHandle;
UnkAtkStartResult fn_710120a274(u8* player, UnkAtkHandle* handle, u32 sound, void* x3, const u8* info);

struct UnkSoundControl98;
struct UnkSoundPlay_l0f3ec8 {
    f32 field_0x0;  // the volume fade: current
    f32 field_0x4;  // start
    f32 field_0x8;  // target
    f32 field_0xc;  // time
    f32 field_0x10;  // elapsed
    u8 pad_0x14[0x14];
    void** field_0x28;  // the sound handle
    UnkAtkPlayer_l0f3ec8* field_0x30;
    UnkAtkPlayer_l0f3ec8* field_0x38;
    u32 field_0x40;  // the sound id
    u8 pad_0x44[0x2e];
    bool field_0x72;  // active
    bool field_0x73;
    u8 pad_0x74[3];
    bool field_0x77;
    bool field_0x78;  // the first player is in use
};
static_assert(__builtin_offsetof(UnkSoundPlay_l0f3ec8, field_0x78) == 0x78, "layout");
void fn_710120e648(void* sound, u32 value);
void fn_710120e650(void* sound, f32 value);

// CLEANUP(steering): barrier: keeps the loads of the arguments in the caller's two branches.
static inline UnkAtkStartResult StartOn(UnkAtkPlayer_l0f3ec8* player, void** handle, u32 sound,
                                        const UnkAtkStartInfo_l0f3ec8& info) {
    __asm__ volatile("");
    return fn_710120a274(reinterpret_cast<u8*>(player), reinterpret_cast<UnkAtkHandle*>(handle), sound, nullptr, reinterpret_cast<const u8*>(&info));
}

bool fn_71000f3ec8(UnkSoundControl98* control, u32 id, bool flag, f32 time, f32 volume) {
    UnkSoundPlay_l0f3ec8* self = reinterpret_cast<UnkSoundPlay_l0f3ec8*>(control);
    if (!self->field_0x72)
        return false;
    self->field_0x73 = flag;

    UnkAtkStartInfo_l0f3ec8 info;
    info.flags |= 0x20000;
    info.field_0xc = id + 0x4000000;
    info.flags |= 2;
    info.loop.SetLooped(self->field_0x73);
    self->field_0x8 = 1.0f;
    self->field_0x0 = 0.0f;
    self->field_0x4 = 0.0f;
    self->field_0xc = time;
    self->field_0x10 = 0.0f;

    UnkAtkStartResult result;
    if (self->field_0x78) {
        result = StartOn(self->field_0x30, self->field_0x28, self->field_0x40, info);
        self->field_0x30->field_0xb0 = 0.0f;
    } else {
        result = StartOn(self->field_0x38, self->field_0x28, self->field_0x40, info);
        self->field_0x38->field_0xb0 = 0.0f;
    }

    if (*self->field_0x28) {
        fn_710120e5d0(*self->field_0x28, __builtin_isnan(volume) ? 0.0f : volume, 0);
        if (*self->field_0x28) {
            fn_710120e648(*self->field_0x28, 0);
            if (*self->field_0x28)
                fn_710120e650(*self->field_0x28, -2.0f);
        }
    }
    self->field_0x77 = true;
    return result.code == 0;
}
