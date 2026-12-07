// Unit 98: (re)starts the sound controller on a sound: stops what was playing, hands the sound to both
// players, zeroes their positions and resets the controller's state. Names and layouts are placeholders.
#include "base/math/UnkSimd.h"
#include "types.h"

struct UnkAtkPlayer98 {
    u8 pad_0x0[0xb4];
    f32 field_0xb4;
    u8 pad_0xb8[4];
    f32 field_0xbc;
};

struct UnkSndSound_b0185;

struct UnkSoundStart98 {
    u8 pad_0x0[0x30];
    UnkAtkPlayer98* field_0x30;
    UnkAtkPlayer98* field_0x38;
    u32 field_0x40;
    u8 pad_0x44[4];
    u64 field_0x48;
    u8 pad_0x50[4];
    u32 field_0x54;
    u8 pad_0x58[0x10];
    s64 field_0x68;
    bool field_0x70;
    bool field_0x71;
    bool field_0x72;  // active
    bool field_0x73;
    bool field_0x74;
    bool field_0x75;
    bool field_0x76;
    bool field_0x77;
    bool field_0x78;  // the first player is in use
    bool field_0x79;
    bool field_0x7a;
    bool field_0x7b;
};

void fn_71000f3768(UnkSndSound_b0185* sound);
void fn_7101204c50(UnkAtkPlayer98* player, void* target, void* sound);
void fn_7101206444(u8* player, void* target);
void fn_71012053d4(UnkAtkPlayer98* player, const base::math::simd::Vec4& position);
void fn_7101205404(UnkAtkPlayer98* player, const base::math::simd::Vec4& velocity);

void fn_71000f37e8(UnkSoundStart98* self, void* target, void* sound, u32 id, u64 key) {
    if (self->field_0x72)
        fn_71000f3768(reinterpret_cast<UnkSndSound_b0185*>(self));
    fn_7101204c50(self->field_0x30, target, sound);
    fn_7101206444(reinterpret_cast<u8*>(self->field_0x38), target);
    fn_71012053d4(self->field_0x30, base::math::simd::Vec4{0.0f, 0.0f, 0.0f, 0.0f});
    fn_7101205404(self->field_0x30, base::math::simd::Vec4{0.0f, 0.0f, 0.0f, 0.0f});
    self->field_0x74 = false;
    self->field_0x75 = false;
    self->field_0x76 = false;
    self->field_0x73 = false;
    self->field_0x72 = true;
    self->field_0x78 = sound != nullptr;
    self->field_0x40 = id;
    self->field_0x48 = key;
    self->field_0x79 = false;
    self->field_0x77 = false;
    self->field_0x7a = false;
    self->field_0x7b = false;
    self->field_0x54 = 0;
    self->field_0x68 = -1;
    self->field_0x70 = false;
    self->field_0x71 = false;
}
