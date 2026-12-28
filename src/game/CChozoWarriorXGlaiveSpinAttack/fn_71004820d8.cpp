// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x68 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkRecord_4820d8 {
    u8 pad_0x0[0x8];
    u8 field_0x8[32];
    u64 field_0x28;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u8 pad_0x3c[0x4];
    u64 field_0x40;
    u64 field_0x48;
    u8 pad_0x50[0x8];
    u8 field_0x58[16];
    WeakHandle* field_0x68;
};

UnkRecord_4820d8* fn_71004820d8(UnkRecord_4820d8* self, const UnkRecord_4820d8* other) {
    __builtin_memcpy(self->field_0x8, other->field_0x8, 32);
    self->field_0x28 = other->field_0x28;
    self->field_0x30 = other->field_0x30;
    self->field_0x34 = other->field_0x34;
    self->field_0x38 = other->field_0x38;
    self->field_0x40 = other->field_0x40;
    self->field_0x48 = other->field_0x48;
    __builtin_memcpy(self->field_0x58, other->field_0x58, 16);
    if (self != other)
        CopyWeakRef(&self->field_0x68, other->field_0x68);
    return self;
}
