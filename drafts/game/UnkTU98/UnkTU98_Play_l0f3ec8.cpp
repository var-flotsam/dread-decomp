// Unit 98: starts the controller's sound on its current player with a fade-in of `time` seconds and
// sets the sound's volume and send; whether the start succeeded. Names and layouts are placeholders.
#include "game/UnkTU2772.h"
#include "types.h"

// nn::atk's start info, as src/base/snd/CSoundSystemATK.cpp lays it out.
struct UnkAtkOutput {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
    u8 field_0x3;
    u16 field_0x4;
    u16 field_0x6;
    u16 field_0x8;
    u16 field_0xa;
    u8 field_0xc;
    u8 pad_0xd;

    UnkAtkOutput()
        : field_0x0(0x7f), field_0x1(0), field_0x2(0), field_0x3(0), field_0x4(0x40), field_0x6(0),
          field_0x8(0xffff), field_0xa(0), field_0xc(0) {}
};
static_assert(sizeof(UnkAtkOutput) == 0xe, "UnkAtkOutput layout");

struct UnkAtkStartInfo {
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
    u64 field_0x70;
    u32 field_0x78;
    f32 field_0x7c;
    u8 field_0x80;
    u8 field_0x81;
    u8 field_0x82;
    u8 field_0x83;
    u8 field_0x84;
    u8 field_0x85;
    u8 field_0x86;
    u8 pad_0x87;
    UnkAtkOutput outputs[8];  // 0x88
    u32 field_0xf8;
    s32 field_0xfc;
    u64 field_0x100;
    u8 field_0x108;
    u8 pad_0x109[0x3];
    s32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x4];
    u64 field_0x118;
    u8 field_0x120;
    u8 pad_0x121[0x3];
    u32 field_0x124;
    u32 field_0x128;
    u8 field_0x12c;
    u8 pad_0x12d[0x3];
    u32 flags2;  // 0x130
    bool field_0x134;
    u8 pad_0x135[0x3];
    u8 field_0x138;
    u8 pad_0x139[0x7];
    u64 field_0x140;
    u64 field_0x148;
    u64 field_0x150;
    u64 field_0x158;
    u8 field_0x160;
    u8 pad_0x161[0x7];

    UnkAtkStartInfo()
        : flags(0), field_0x18(0), field_0x20(0), field_0x28(-1), field_0x30(-1), field_0x38(0),
          field_0x40(0), field_0x48(0), field_0x50(0), field_0x58(0), field_0x60(0), field_0x68(0),
          field_0x70(0), field_0x78(0), field_0x7c(1.0f), field_0x80(0x7f), field_0x81(0), field_0x82(0),
          field_0x83(0), field_0x84(0), field_0x85(0), field_0x86(0), field_0xf8(0), field_0xfc(-1),
          field_0x100(0), field_0x108(0), field_0x118(0), field_0x120(0), field_0x124(0), field_0x128(0x7f),
          field_0x12c(0), flags2(0), field_0x138(0), field_0x140(0), field_0x148(0), field_0x150(0),
          field_0x158(0), field_0x160(1) {}
};
static_assert(sizeof(UnkAtkStartInfo) == 0x168, "UnkAtkStartInfo layout");

struct UnkAtkPlayerVolume98 {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;  // volume
};

s32 fn_710120a274(u8* player, void** handle, u32 sound, void* x3, const u8* info);

struct UnkSoundPlay98 {
    f32 field_0x0;  // the volume fade: current
    f32 field_0x4;  // start
    f32 field_0x8;  // target
    f32 field_0xc;  // time
    f32 field_0x10;  // elapsed
    u8 pad_0x14[0x14];
    void** field_0x28;  // the sound handle
    UnkAtkPlayerVolume98* field_0x30;
    UnkAtkPlayerVolume98* field_0x38;
    u32 field_0x40;  // the sound id
    u8 pad_0x44[0x2e];
    bool field_0x72;  // active
    bool field_0x73;
    u8 pad_0x74[3];
    bool field_0x77;
    bool field_0x78;  // the first player is in use

    UnkAtkPlayerVolume98*& Player() { return field_0x78 ? field_0x30 : field_0x38; }

    s32 Start(const UnkAtkStartInfo* info) {
        return fn_710120a274(reinterpret_cast<u8*>(Player()), field_0x28, field_0x40, nullptr,
                             reinterpret_cast<const u8*>(info));
    }
};
static_assert(__builtin_offsetof(UnkSoundPlay98, field_0x78) == 0x78, "layout");
void fn_710120e648(void* sound, u32 value);
void fn_710120e650(void* sound, f32 value);

bool fn_71000f3ec8(UnkSoundPlay98* self, u32 id, bool flag, f32 time, f32 volume) {
    if (!self->field_0x72)
        return false;
    self->field_0x73 = flag;

    UnkAtkStartInfo info;
    info.flags |= 0x20002;
    info.field_0xc = id + 0x4000000;
    info.flags2 |= 1;
    info.field_0x134 = self->field_0x73;

    self->field_0x8 = 1.0f;
    self->field_0x0 = 0.0f;
    self->field_0x4 = 0.0f;
    self->field_0xc = time;
    self->field_0x10 = 0.0f;

    s32 result = self->Start(&info);
    self->Player()->field_0xb0 = 0.0f;

    if (*self->field_0x28) {
        fn_710120e5d0(*self->field_0x28, __builtin_isnan(volume) ? 0.0f : volume, 0);
        if (*self->field_0x28) {
            fn_710120e648(*self->field_0x28, 0);
            if (*self->field_0x28)
                fn_710120e650(*self->field_0x28, -2.0f);
        }
    }
    self->field_0x77 = true;
    return result == 0;
}
