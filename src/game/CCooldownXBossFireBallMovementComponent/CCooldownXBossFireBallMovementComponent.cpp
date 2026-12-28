// The constructor of CCooldownXBossFireBallMovementComponent (vtable 0x7101a3f7f8) over the
// movement base constructor fn_7100ac2c5c: clears 0x5d8..0x5e5 and the pointers at +0x5e8 and
// +0x5f0, then finishes in fn_7100023854.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CProjectileMovement.h"
#include "types.h"

// Declared as src/game/animtree/CLayerNode/fn_71002e4894.cpp does.
struct UnkNode;
struct UnkFireBallMovementBase;
extern void* g_unk_7101a3f7f8[];

struct UnkFireBallMovement {
    void** vtable;
    u8 pad_0x8[0x5d0];
    u32 field_0x5d8;
    f32 field_0x5dc;
    f32 field_0x5e0;
    bool field_0x5e4;
    bool field_0x5e5;
    void* field_0x5e8;
    void* field_0x5f0;
};

void fn_71004d7d2c(UnkFireBallMovement* self) {
    fn_7100ac2c5c(self);
    self->vtable = g_unk_7101a3f7f8 + 2;
    self->field_0x5d8 = 0;
    self->field_0x5dc = 0.0f;
    self->field_0x5e0 = 0.0f;
    self->field_0x5e4 = false;
    self->field_0x5e5 = false;
    self->field_0x5e8 = nullptr;
    self->field_0x5f0 = nullptr;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
