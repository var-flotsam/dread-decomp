// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x78 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"

struct UnkRecord_438440 {
    u8 pad_0x0[0x8];
    u8 field_0x8[32];
    u8 field_0x28[32];
    u64 field_0x48;
    u8 field_0x50[16];
    u8 pad_0x60[0x8];
    u8 field_0x68[16];
    WeakHandle* field_0x78;
};

UnkRecord_438440* fn_7100438440(UnkRecord_438440* self, const UnkRecord_438440* other) {
    __builtin_memcpy(self->field_0x8, other->field_0x8, 32);
    __builtin_memcpy(self->field_0x28, other->field_0x28, 32);
    self->field_0x48 = other->field_0x48;
    __builtin_memcpy(self->field_0x50, other->field_0x50, 16);
    __builtin_memcpy(self->field_0x68, other->field_0x68, 16);
    if (self != other)
        CopyWeakRef(&self->field_0x78, other->field_0x78);
    return self;
}
