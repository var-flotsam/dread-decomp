// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkRecord_4c3034 {
    u8 pad_0x0[0x8];
    u8 field_0x8[32];
    u64 field_0x28;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    u8 field_0x58[9];
    u8 pad_0x61[0x7];
    u8 field_0x68[13];
    u8 pad_0x75[0xb];
    u8 field_0x80[16];
    WeakHandle* field_0x90;
};

UnkRecord_4c3034* fn_71004c3034(UnkRecord_4c3034* self, const UnkRecord_4c3034* other) {
    __builtin_memcpy(self->field_0x8, other->field_0x8, 32);
    self->field_0x28 = other->field_0x28;
    self->field_0x30 = other->field_0x30;
    self->field_0x34 = other->field_0x34;
    self->field_0x38 = other->field_0x38;
    self->field_0x3c = other->field_0x3c;
    self->field_0x40 = other->field_0x40;
    self->field_0x44 = other->field_0x44;
    self->field_0x48 = other->field_0x48;
    self->field_0x4c = other->field_0x4c;
    self->field_0x54 = other->field_0x54;
    self->field_0x50 = other->field_0x50;
    __builtin_memcpy(self->field_0x58, other->field_0x58, 9);
    __builtin_memcpy(self->field_0x68, other->field_0x68, 13);
    __builtin_memcpy(self->field_0x80, other->field_0x80, 16);
    if (self != other)
        CopyWeakRef(&self->field_0x90, other->field_0x90);
    return self;
}
