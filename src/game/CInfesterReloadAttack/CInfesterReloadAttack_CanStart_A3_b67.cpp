// CInfesterReloadAttack's unit (tools/tu_map.py unit 886): the base attack's check (fn_7100360b84),
// and the owner's movement (+0x1f0, a CEnemyMovement) in mode 1 (fn_71010cc3a4); then the flag at
// +0x146dc of the owner's CInfesterAIComponent (+0x240).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAttackOwnerView.h"
#include "types.h"
#include "game/CAttack.h"
#include "game/UnkInfesterAI2_ovb0130.h"

struct UnkInfesterAttack_A3_b67;

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
u8 fn_71005c55f4(UnkInfesterAttack_A3_b67* attack, void* arg, u32 mode) {
    auto* self = reinterpret_cast<UnkAttackOwnerView*>(attack);
    bool ok = fn_7100360b84(reinterpret_cast<CAttack*>(self), arg, mode);
    auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    auto* infester = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678())
                         ? reinterpret_cast<UnkInfesterAI2_ovb0130*>(ai)
                         : nullptr;
    auto* mv = reinterpret_cast<base::reflection::ReflectedObject*>(reinterpret_cast<void**>(self->owner)[0x1f0 / 8]);
    void* movement = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
    if ((fn_71010cc3a4(movement) == 1) & ok)
        return infester->field_0x146dc;
    return false;
}
