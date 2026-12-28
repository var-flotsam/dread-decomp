// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x50 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkRecord_3e16b4 {
    u8 pad_0x0[0x8];
    u8 field_0x8[32];
    u8 field_0x28[16];
    u8 pad_0x38[0x8];
    u8 field_0x40[16];
    WeakHandle* field_0x50;
    u8 field_0x58[1];
};

UnkRecord_3e16b4* fn_71003e16b4(UnkRecord_3e16b4* self, const UnkRecord_3e16b4* other) {
    __builtin_memcpy(self->field_0x8, other->field_0x8, 32);
    __builtin_memcpy(self->field_0x28, other->field_0x28, 16);
    __builtin_memcpy(self->field_0x40, other->field_0x40, 16);
    if (self != other)
        CopyWeakRef(&self->field_0x50, other->field_0x50);
    __builtin_memcpy(self->field_0x58, other->field_0x58, 1);
    return self;
}
