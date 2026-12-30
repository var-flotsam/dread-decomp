// CChozoRobotSoldierDashSlashAttack's unit (tools/tu_map.py): when the owner's (+0x8) component at +0x240 is
// a CChozoRobotSoldierAIComponent that accepts the argument (fn_71004745a8) and the owner's sub-object at
// +0x220 exists: while the flag at +0x44 is set, asks the sub-object about one hash (fn_710117ae38) and,
// if it answers, sends it a zero under another (refl_SendActionToTrack); with the flag clear it clears +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "../../game_s2/UnkSpitSend.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkChozoRobotSoldierDashSlashAttack_7100468c94.h"
#include "game/UnkTU1730.h"

struct UnkCrsDash_b58;
void fn_7100468de0(UnkCrsDash_b58* attack, void* arg) {
    auto* self = reinterpret_cast<UnkChozoRobotSoldierDashSlashAttack_7100468c94*>(attack);
    auto* component = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710046ea2c()) || !fn_71004745a8(component, arg))
        return;
    auto* target = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!target)
        return;
    if (!self->field_0x44) {
        self->field_0x40 = 0;
        return;
    }
    if (fn_710117ae38(target, 0xfb7d4bc21bc9379a, false)) {
        base::reflection::refl_SendActionToTrack(self->owner->field_0x220, 0x79e25f7bf69fa4f7, 0xf4061ff25a2163d6, 0,
                                       &g_action_blend_time_default, &g_anim_time_ref_from_playing_fraction);
    }
}
