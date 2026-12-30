// CEnemyMovementWalkingAnims' constructor: vtable g_unk_7101a38c40 + 0x10, then the seven animation ids "relax",
// "walk", "back", "walkinit", "backinit", "walkend" and "backend" (as inlined in
// src/game/CCharClassChozoRobotSoldierAIComponent/fn_710046e130.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CCharClassChozoRobotSoldierAIComponent.h"
#include "reflected/CEnemyMovementWalkingAnims.h"
#include "types.h"

using base::global::CStrId;

struct UnkEnemyMovementWalkingAnims_A5_b68;
void fn_71009689cc(UnkEnemyMovementWalkingAnims_A5_b68* anims) {
    auto* self = reinterpret_cast<CEnemyMovementWalkingAnims*>(anims);
    *reinterpret_cast<void***>(self) = &g_unk_7101a38c40[2];
    new (&self->sRelaxAnim) CStrId("relax", true);
    new (&self->sFrontAnim) CStrId("walk", true);
    new (&self->sBackAnim) CStrId("back", true);
    new (&self->sFrontInitAnim) CStrId("walkinit", true);
    new (&self->sBackInitAnim) CStrId("backinit", true);
    new (&self->sFrontEndAnim) CStrId("walkend", true);
    new (&self->sBackEndAnim) CStrId("backend", true);
}
