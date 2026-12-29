// CGroundShockerAttack's unit (tools/tu_map.py unit 856): fn_71005a0a48. The base attack's check
// (fn_7100360b84) with a target; when the owner's AI component (+0x240) is a
// CGroundShockerAIComponent, also that it is not busy (fn_71005a4be8), and then its own answer
// (fn_71005a4cf0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGroundShockerAIComponent.h"
#include "game/UnkAttackOwnerView.h"
#include "types.h"
#include "game/CAttack.h"


struct UnkShockerAI_b62a3;
bool fn_71005a4cf0(UnkShockerAI_b62a3* self);

struct UnkGroundShockerAttack_b63a3;  // a UnkAttackOwnerView

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
bool CGroundShockerAttack_CanStart(UnkGroundShockerAttack_b63a3* attack, void* arg, u32 mode) {
    auto* self = reinterpret_cast<UnkAttackOwnerView*>(attack);
    bool ok = fn_7100360b84(reinterpret_cast<CAttack*>(attack), arg, mode);
    auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005a4004()))
        ai = nullptr;
    ok = ok & (fn_7100d7c990(self->owner) != nullptr);
    auto* shocker = reinterpret_cast<UnkShockerAI_b62a3*>(ai);
    if (ai && ok)
        ok = !reinterpret_cast<bool (*)(UnkShockerAI_b62a3*)>(fn_71005a4be8)(shocker);
    if (ai && ok)
        return fn_71005a4cf0(shocker);
    return ok;
}
