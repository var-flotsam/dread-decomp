// nn::atk unit: sets a voice's biquad filter from the coefficients derived for the source's cutoff
// value, or from cleared ones when the value is out of range.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkSystem.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkAtkVoice;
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

// The voice's filter parameter built from a set of coefficients.
struct UnkAtkFilterParam_l22f9e0 : UnkAtkVoiceMix {
    explicit UnkAtkFilterParam_l22f9e0(const UnkAtkBiquadCoeffs_l22f9e0& coeffs) {
        field_0x8 = coeffs.value[3];
        field_0xa = coeffs.value[4];
        field_0x2 = coeffs.value[0];
        field_0x4 = coeffs.value[1];
        field_0x6 = coeffs.value[2];
    }
};

static inline void SetFilter(UnkAtkFilterVoice_l22f9e0* self, const UnkAtkFilterSource_l22f9e0* src,
                             UnkAtkVoiceMix* mix) {
    mix->field_0x0 = src->field_0x68;
    fn_710123a6c0(self->voice, 1, mix);
}

void fn_710122f9e0(UnkAtkVoice* voice, f32* params) {
    UnkAtkFilterVoice_l22f9e0* self = reinterpret_cast<UnkAtkFilterVoice_l22f9e0*>(voice);
    const UnkAtkFilterSource_l22f9e0* src = reinterpret_cast<const UnkAtkFilterSource_l22f9e0*>(params);
    if (static_cast<u16>(src->field_0x74 - 1) <= 0x3e7e) {
        UnkAtkBiquadCoeffs_l22f9e0 coeffs;
        if (static_cast<UnkAtkSystem_b0150*>(fn_71001039f8())->b_956)
            coeffs = fn_710122afe8(src->field_0x74, self->field_0xac, 0);
        else
            coeffs = fn_710122afe8(src->field_0x74,
                                   static_cast<UnkAtkSystem_b0150*>(fn_71001039f8())->param.sample_rate, 1);
        UnkAtkFilterParam_l22f9e0 mix(coeffs);
        SetFilter(self, src, &mix);
    } else {
        UnkAtkFilterParam_l22f9e0 mix(UnkAtkBiquadCoeffs_l22f9e0{});
        SetFilter(self, src, &mix);
    }
}
