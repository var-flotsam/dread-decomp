// nn::atk unit: sets a voice's biquad filter from the coefficients derived for the source's cutoff
// value, or from cleared ones when the value is out of range. Names and layouts are placeholders.
#include "game/UnkAtkSystem.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkVoiceMix {
    u8 field_0x0;
    u16 field_0x2;
    u16 field_0x4;
    u16 field_0x6;
    u16 field_0x8;
    u16 field_0xa;
};

struct UnkAtkBiquadCoeffs_l22f9e0 {
    u16 value[5];
};

struct UnkAtkFilterSource_l22f9e0 {
    u8 pad_0x00[0x68];
    u8 field_0x68;
    u8 pad_0x69[0x74 - 0x69];
    u16 field_0x74;
};

struct UnkAtkFilterVoice_l22f9e0 {
    u8 pad_0x00[0x20];
    u8 voice[0x8c];  // 0x20
    u32 field_0xac;
};

UnkAtkBiquadCoeffs_l22f9e0 fn_710122afe8(u32 cutoff, u32 value, u32 flag);
void fn_710123a6c0(void* out, u32 index, const UnkAtkVoiceMix* mix);

void fn_710122f9e0(UnkAtkFilterVoice_l22f9e0* self, UnkAtkFilterSource_l22f9e0* src) {
    UnkAtkVoiceMix mix;
    if (static_cast<u16>(src->field_0x74 - 1) <= 0x3e7e) {
        UnkAtkBiquadCoeffs_l22f9e0 c;
        if (static_cast<UnkAtkSystem_b0150*>(fn_71001039f8())->b_956)
            c = fn_710122afe8(src->field_0x74, self->field_0xac, 0);
        else
            c = fn_710122afe8(src->field_0x74, static_cast<UnkAtkSystem_b0150*>(fn_71001039f8())->param.sample_rate, 1);
        mix.field_0xa = c.value[4];
        mix.field_0x8 = c.value[3];
        mix.field_0x2 = c.value[0];
        mix.field_0x4 = c.value[1];
        mix.field_0x6 = c.value[2];
    } else {
        mix.field_0xa = 0;
        mix.field_0x8 = 0;
        mix.field_0x6 = 0;
        mix.field_0x4 = 0;
        mix.field_0x2 = 0;
    }
    mix.field_0x0 = src->field_0x68;
    fn_710123a6c0(self->voice, 1, &mix);
}
