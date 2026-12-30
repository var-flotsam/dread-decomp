// CChozoRobotSoldierDashSlashAttack's unit (tools/tu_map.py): while the flag at +0x44 is set, asks the
// owner's (+0x8) sub-object at +0x220 about one hash (fn_710117ae38) and, if it answers, sends it a zero
// under another (refl_SendActionToTrack, base/reflection/UnkReflStatics.h); with the flag clear it clears +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkChozoRobotSoldierDashSlashAttack_7100468c94.h"
#include "game/UnkTU1730.h"

struct UnkCrsDash_b57;
void fn_7100468c94(UnkCrsDash_b57* attack) {
    auto* self = reinterpret_cast<UnkChozoRobotSoldierDashSlashAttack_7100468c94*>(attack);
    auto* target = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!target) {
        return;
    }
    if (!self->field_0x44) {
        self->field_0x40 = 0;
        return;
    }
    if (fn_710117ae38(target, 0xfb7d4bc21bc9379a, false)) {
        base::reflection::refl_SendActionToTrack(self->owner->field_0x220, 0x1303e8318358324f, 0xf4061ff25a2163d6, 0,
                                       &g_action_blend_time_default, &g_anim_time_ref_from_playing_fraction);
    }
}
