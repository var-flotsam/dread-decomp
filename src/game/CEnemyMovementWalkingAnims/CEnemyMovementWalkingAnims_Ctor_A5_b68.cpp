// CEnemyMovementWalkingAnims' constructor: vtable g_unk_7101a38c40 + 0x10, then the seven animation ids "relax",
// "walk", "back", "walkinit", "backinit", "walkend" and "backend" (as inlined in
// src/game/CCharClassChozoRobotSoldierAIComponent/fn_710046e130.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnemyMovementWalkingAnims_A5_b68 {
    void** vtable;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    CStrId field_0x20;
    CStrId field_0x28;
    CStrId field_0x30;
    CStrId field_0x38;
};

void fn_71009689cc(UnkEnemyMovementWalkingAnims_A5_b68* self) {
    self->vtable = &g_unk_7101a38c40[2];
    new (&self->field_0x8) CStrId("relax", true);
    new (&self->field_0x10) CStrId("walk", true);
    new (&self->field_0x18) CStrId("back", true);
    new (&self->field_0x20) CStrId("walkinit", true);
    new (&self->field_0x28) CStrId("backinit", true);
    new (&self->field_0x30) CStrId("walkend", true);
    new (&self->field_0x38) CStrId("backend", true);
}
