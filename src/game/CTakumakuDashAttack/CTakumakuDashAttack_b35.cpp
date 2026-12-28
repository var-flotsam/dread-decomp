// A CTakumakuDashAttack check: the base attack's check (fn_7100360b84) passes and the actor has a target
// (fn_7100d7c990; the lookup runs whatever the base check says).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/CAttack.h"


bool CTakumakuDashAttack_CheckBaseAndHasTarget(UnkAttackBase* self, void* a, u32 b) {
    bool ok = fn_7100360b84(reinterpret_cast<CAttack*>(self), a, b);
    UnkActor* target = self->field_0x8 ? fn_7100d7c990(self->field_0x8) : nullptr;
    return ok && target;
}
