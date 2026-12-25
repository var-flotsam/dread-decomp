// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x58 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkRecord_43b0f4 {
    u8 pad_0x0[0x8];
    u8 field_0x8[32];
    u8 field_0x28[32];
    u64 field_0x48;
    u64 field_0x50;
    WeakHandle* field_0x58;
    u8 field_0x60[1];
};

UnkRecord_43b0f4* fn_710043b0f4(UnkRecord_43b0f4* self, const UnkRecord_43b0f4* other) {
    __builtin_memcpy(self->field_0x8, other->field_0x8, 32);
    __builtin_memcpy(self->field_0x28, other->field_0x28, 32);
    self->field_0x48 = other->field_0x48;
    self->field_0x50 = other->field_0x50;
    if (self != other)
        CopyWeakRef(&self->field_0x58, other->field_0x58);
    __builtin_memcpy(self->field_0x60, other->field_0x60, 1);
    return self;
}
