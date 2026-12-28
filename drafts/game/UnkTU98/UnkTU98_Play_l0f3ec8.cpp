// Unit 98: starts the controller's sound on its current player with a fade-in of `time` seconds and
// sets the sound's volume and send; whether the start succeeded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "types.h"

// A track of nn::atk's start info: its levels, its filters and the channels it plays on.
struct UnkAtkTrack_l0f3ec8 {
    u8 volume;
    u8 pan;
    u8 span;
    u8 flags;  // left unset
    u8 main_send;
    u8 fx_send[3];
    u8 lpf;
    u8 biquad_type;
    u8 biquad_value;
    u8 channel_count;
    s8 channels[2];

    UnkAtkTrack_l0f3ec8()
        : volume(0), pan(0), span(0), main_send(127), lpf(64), biquad_type(0), biquad_value(0), channel_count(0) {
        for (s32 i = 0; i < 2; ++i)
            channels[i] = -1;
        for (s32 i = 0; i < 3; ++i)
            fx_send[i] = 0;
    }
};
static_assert(sizeof(UnkAtkTrack_l0f3ec8) == 0xe, "UnkAtkTrack_l0f3ec8 layout");

// The levels of a whole stream and its tracks.
struct UnkAtkStream_l0f3ec8 {
    u32 field_0x0;
    f32 pitch;
    u8 main_send;
    u8 fx_send[3];
    UnkAtkTrack_l0f3ec8 tracks[8];  // 0xc
    u32 field_0x7c;
    u32 field_0x80;
    s32 field_0x84;

    UnkAtkStream_l0f3ec8()
        : field_0x0(0), pitch(1.0f), main_send(127), field_0x7c(0), field_0x80(0), field_0x84(-1) {
        for (s32 i = 0; i < 3; ++i)
            fx_send[i] = 0;
    }
};

struct UnkAtkPart_l0f3ec8 {
    u64 field_0x0;
    u8 field_0x8;
    u8 pad_0x9[0x3];
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;

    UnkAtkPart_l0f3ec8() : field_0x0(0), field_0x8(0), field_0xc(0), field_0x10(0x7f), field_0x14(0) {}
};

// nn::atk's start info of a sound.
struct UnkAtkStartInfo_l0f3ec8 {
    u32 flags;  // 0x0, which of the fields below apply
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x8];
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    s64 field_0x28;
    s64 field_0x30;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;
    u32 field_0x60;
    u32 field_0x64;
    u8 field_0x68;
    u8 pad_0x69[0x7];
    u32 field_0x70;
    u32 field_0x74;
    UnkAtkStream_l0f3ec8 stream;  // 0x78
    u64 field_0x100;
    u8 field_0x108;
    u8 pad_0x109[0x3];
    s32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x4];
    UnkAtkPart_l0f3ec8 field_0x118;
    u32 flags2;  // 0x130
    bool field_0x134;
    u8 pad_0x135[0x3];
    u8 field_0x138;
    u8 pad_0x139[0x7];
    u32 field_0x140;
    u32 field_0x144;
    u32 field_0x148;
    u32 field_0x14c;
    u32 field_0x150;
    u32 field_0x154;
    u32 field_0x158;
    u32 field_0x15c;
    u8 field_0x160;
    u8 pad_0x161[0x7];

    UnkAtkStartInfo_l0f3ec8()
        : flags(0), field_0x18(0), field_0x1c(0), field_0x20(0), field_0x24(0), field_0x28(-1), field_0x30(-1), field_0x38(0), field_0x3c(0),
          field_0x40(0), field_0x44(0), field_0x48(0), field_0x4c(0), field_0x50(0), field_0x54(0), field_0x58(0), field_0x5c(0), field_0x60(0), field_0x64(0), field_0x68(0),
          field_0x70(0), field_0x74(0),
          field_0x100(0), field_0x108(0), field_0x10c(0), field_0x110(0), flags2(0), field_0x138(0), field_0x140(0), field_0x144(0), field_0x148(0), field_0x14c(0), field_0x150(0), field_0x154(0),
          field_0x158(0), field_0x15c(0), field_0x160(1) {}
};
static_assert(sizeof(UnkAtkStartInfo_l0f3ec8) == 0x168, "UnkAtkStartInfo_l0f3ec8 layout");

struct UnkAtkPlayer_l0f3ec8 {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;  // volume
};

struct UnkAtkStartResult_l0f3ec8 {
    s32 code;
};

UnkAtkStartResult_l0f3ec8 fn_710120a274(u8* player, void** handle, u32 sound, void* x3, const u8* info);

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
static inline UnkAtkStartResult_l0f3ec8 StartOn(UnkAtkPlayer_l0f3ec8* player, void** handle, u32 sound,
                          const UnkAtkStartInfo_l0f3ec8& info) {
    __asm__ volatile("");
    return fn_710120a274(reinterpret_cast<u8*>(player), handle, sound, nullptr, reinterpret_cast<const u8*>(&info));
}

bool fn_71000f3ec8(UnkSoundPlay_l0f3ec8* self, u32 id, bool flag, f32 time, f32 volume) {
    if (!self->field_0x72)
        return false;
    self->field_0x73 = flag;

    UnkAtkStartInfo_l0f3ec8 info;
    info.field_0xc = id + 0x4000000;
    info.flags |= 0x20002;
    info.flags2 |= 1;
    info.field_0x134 = self->field_0x73;

    self->field_0x8 = 1.0f;
    self->field_0x0 = 0.0f;
    self->field_0x4 = 0.0f;
    self->field_0xc = time;
    self->field_0x10 = 0.0f;

    UnkAtkStartResult_l0f3ec8 result;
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
