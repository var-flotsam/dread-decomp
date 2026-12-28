// CShakernautDoubleGroundShockAttack's unit: whether the attack can start: the base attack's check
// (fn_7100360b84), except that when the actor's target has an object at +0x208 that fn_71009e12d0
// accepts, it cannot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkAttack.h"
#include "game/CAttack.h"
#include "game/UnkTU1501.h"

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71006a43c4(UnkAttackBase* self, void* a, u32 b) {
    bool ok = fn_7100360b84(reinterpret_cast<CAttack*>(self), a, b);
    if (ok) {
        UnkActor* target = fn_7100d7c990(self->field_0x8);
        if (target && target->field_0x208)
            ok &= !fn_71009e12d0(target->field_0x208);
    }
    return ok;
}
