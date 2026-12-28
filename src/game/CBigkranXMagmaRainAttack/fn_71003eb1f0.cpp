// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x50 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCallback_kr.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkRecord_3eb1f0 : CAttack {
    u8 field_0x28[16];
    void* field_0x38;
    UnkCallback_kr field_0x40;
    WeakHandle* field_0x50;
    u64 field_0x58;
};

UnkRecord_3eb1f0* fn_71003eb1f0(UnkRecord_3eb1f0* self, const UnkRecord_3eb1f0* other) {
    static_cast<CAttack&>(*self) = *other;
    __builtin_memcpy(self->field_0x28, other->field_0x28, 16);
    self->field_0x40 = other->field_0x40;
    if (self != other)
        CopyWeakRef(&self->field_0x50, other->field_0x50);
    self->field_0x58 = other->field_0x58;
    return self;
}

// The same for a record in another unit, with an 8-byte field at +0x28 and the weak reference at
// +0x48 (fn_71005c5b94).
struct UnkRecord_71005c5b94 : CAttack {
    u64 field_0x28;
    void* field_0x30;
    UnkCallback_kr field_0x38;
    WeakHandle* field_0x48;
    u64 field_0x50;
};

UnkRecord_71005c5b94* fn_71005c5b94(UnkRecord_71005c5b94* self, const UnkRecord_71005c5b94* other) {
    static_cast<CAttack&>(*self) = *other;
    self->field_0x28 = other->field_0x28;
    self->field_0x38 = other->field_0x38;
    if (self != other)
        CopyWeakRef(&self->field_0x48, other->field_0x48);
    self->field_0x50 = other->field_0x50;
    return self;
}
