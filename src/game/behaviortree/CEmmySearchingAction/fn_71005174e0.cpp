// Resets a component: marks its two ids as unset, tells the target of the weak handle at +0x58 to forget
// the listener at +0x40 and drops the handle, clears two flags, runs the base reset (fn_710051db44),
// hands a default parameter block to the owner's target (+0x298) and, if the owner's object at +0x1f0 is
// an enemy movement, clears the two words at +0x19e0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CEmmyStateAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"

using base::reflection::CClass;

struct UnkMover_5174e0 {
    void** vtable;
    u8 pad_0x8[0x19d8];
    u64 field_0x19e0;
    u64 field_0x19e8;
};

struct UnkOwner_71005174e0 {
    u8 pad_0x0[0x1f0];
    UnkMover_5174e0* field_0x1f0;
    u8 pad_0x1f8[0xa0];
    void* field_0x298;
};

struct UnkComponent_71005174e0 {
    u8 pad_0x0[0x18];
    UnkOwner_71005174e0* field_0x18;
    u8 pad_0x20[0x10];
    u64 field_0x30;
    u64 field_0x38;
    u8 field_0x40[0x18];
    WeakHandle* field_0x58;
    u8 pad_0x60[4];
    u8 field_0x64;
    u8 pad_0x65[0x12a8c];
    u8 field_0x12af1;
};

void fn_71005174e0(UnkComponent_71005174e0* self, u32 arg) {
    self->field_0x30 = ~0ull;
    self->field_0x38 = ~0ull;
    if (WeakHandle* handle = self->field_0x58) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x40);
        ResetRef(&self->field_0x58);
    }
    self->field_0x12af1 = 0;
    self->field_0x64 = 0;
    fn_710051db44(self, arg);
    if (void* target = self->field_0x18->field_0x298) {
        UnkParams params;
        __builtin_memset(params.field_0x8, 0, 13);
        params.field_0x30 = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.vtable = g_unk_7101a25b10 + 2;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        params.field_0x18 = 0;
        params.field_0x1c = 1;
        fn_71006f4b0c(target, &params, 1);
    }
    UnkMover_5174e0* mover = self->field_0x18->field_0x1f0;
    if (mover) {
        if (fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkMover_5174e0*)>(mover->vtable[0])(mover), fn_71010c74e0())) {
            mover->field_0x19e8 = 0;
            mover->field_0x19e0 = 0;
        }
    }
}
