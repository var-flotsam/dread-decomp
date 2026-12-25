// CEnemyMovement unit: reset of the movement. Runs the base reset, applies the owner's mode to the state
// machine, plays the fall animation when asked, drops the owner's contact shape and reports the new view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkResetMovement_l0c8694;

struct UnkResetState_l0c8694 {
    void** vtable;
    u8 pad_0x8[8];
    s32 id;  // 0x10
    void vf_0x70(bool flag) { reinterpret_cast<void (*)(UnkResetState_l0c8694*, bool)>(vtable[0x70 / 8])(this, flag); }
};

struct UnkResetAi_l0c8694 {
    void** vtable;
    void vf_0x1a8(s32* mode) { reinterpret_cast<void (*)(UnkResetAi_l0c8694*, s32*)>(vtable[0x1a8 / 8])(this, mode); }
};

struct UnkResetActor_l0c8694 {
    u8 pad_0x0[0x240];
    UnkResetAi_l0c8694* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* field_0x298;  // 0x298
};

struct UnkResetOwner_l0c8694 {
    u8 pad_0x0[0x70];
    s32 mode;  // 0x70
};

struct UnkResetMovement_l0c8694 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkResetActor_l0c8694* actor;  // 0x30
    u8 pad_0x38[0x7a4 - 0x38];
    s32 mode;  // 0x7a4
    u8 pad_0x7a8[0x848 - 0x7a8];
    UnkResetState_l0c8694* state;  // 0x848
    u8 pad_0x850[0x1c18 - 0x850];
    UnkResetOwner_l0c8694* owner;  // 0x1c18
};

void CCharacterMovement_Reset(UnkResetMovement_l0c8694* self, bool flag);
void fn_71006f4d5c(void* p);

void fn_71010c8694(UnkResetMovement_l0c8694* self, bool flag) {
    CCharacterMovement_Reset(self, flag);
    if (self->owner) {
        s32 mode = self->owner->mode;
        if (self->actor->ai)
            self->actor->ai->vf_0x1a8(&mode);
        self->mode = mode;
        if (flag && self->state)
            self->state->vf_0x70(flag);
    }
    if (self->actor->field_0x298)
        fn_71006f4d5c(self->actor->field_0x298);
}
