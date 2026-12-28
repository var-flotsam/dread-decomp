// Unit 1159: resets an object's state fields to their defaults, then assigns a colour and clears
// two flags on its owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1160.h"
#include "types.h"

struct UnkOwner1159 {
    u8 pad_0x00[0x22];
    u8 field_0x22;
    u8 field_0x23;
};

struct UnkReset1159 {
    u64 pad_0x00;
    u64 field_0x08;
    u64 field_0x10;
    UnkOwner1159* owner;
    s32 field_0x20;
    u8 field_0x24;
    u8 field_0x25;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u8 pad_0x38[0x14];
    u8 field_0x4c;
    u8 pad_0x4d[3];
    u64 field_0x50;
    u64 field_0x58;
    u32 field_0x60;
    u8 pad_0x64[4];
    f32 field_0x68;
    u32 field_0x6c;
    u32 field_0x70;
    u8 pad_0x74[4];
    u8 sub_0x78[0x60];
    u32 field_0xd8;
    u8 pad_0xdc[0x2c];
    base::color::CColor4F color_0x108;
    base::color::CColor4F color_0x118;
    u8 pad_0x128[0x5c];
    f32 field_0x184;
    u8 field_0x188;
};
static_assert(__builtin_offsetof(UnkReset1159, field_0x188) == 0x188);
static_assert(__builtin_offsetof(UnkReset1159, color_0x118) == 0x118);
static_assert(__builtin_offsetof(UnkReset1159, field_0xd8) == 0xd8);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100744d90(UnkUnit2560Element* element) {
    // This unit's view of the element: the shared header names only the fields other units use.
    UnkReset1159* self = reinterpret_cast<UnkReset1159*>(element);
    self->field_0x20 = -1;
    self->field_0x2c = 0;
    self->field_0x30 = 0;
    self->field_0x34 = 0;
    self->field_0x4c = 0;
    self->field_0x60 = 0;
    self->field_0x68 = 1.0f;
    self->field_0x6c = 0;
    self->field_0x70 = 0;
    self->field_0x24 = 0;
    self->field_0x08 = 0;
    self->field_0x10 = 0;
    self->field_0x50 = 0;
    self->field_0x58 = 0;
    self->field_0xd8 = 0;
    fn_710074580c(self->sub_0x78);
    self->color_0x118 = self->color_0x108;
    self->field_0x25 = 1;
    self->field_0x28 = 0;
    self->field_0x184 = 1.0f;
    self->field_0x188 = 1;
    if (self->owner) {
        self->owner->field_0x22 = 0;
        self->owner->field_0x23 = 0;
    }
}
